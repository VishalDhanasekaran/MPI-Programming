import pygame
import random
from mpi4py import MPI
import sys

# MPI Setup
comm = MPI.COMM_WORLD
rank = comm.Get_rank()
size = comm.Get_size()

if rank == 0:
    pygame.init()
    window = pygame.display.set_mode((800, 400))
    pygame.display.set_caption('Pong - MPI Parallel')
    clock = pygame.time.Clock()
else:
    window = None
    clock = None

# Game constants
WIDTH = 800
HEIGHT = 400
PADDLE_WIDTH = 10
PADDLE_HEIGHT = 60
PADDLE_SPEED = 5
BALL_RADIUS = 10
BALL_SPEED_X = 4
BALL_SPEED_Y = 4

BLACK = (0, 0, 0)
WHITE = (255, 255, 255)

# Initialize game state
game_state = {
    'ball_x': WIDTH // 2,
    'ball_y': HEIGHT // 2,
    'ball_dir_x': 1 if rank == 0 else 0,
    'ball_dir_y': 1 if rank == 0 else 0,
    'left_paddle_y': HEIGHT // 2 - PADDLE_HEIGHT // 2,
    'right_paddle_y': HEIGHT // 2 - PADDLE_HEIGHT // 2,
    'running': True,
    'left_score': 0,
    'right_score': 0
}

# Broadcast initial state to all processes
game_state = comm.bcast(game_state, root=0)

running = True
frame = 0

while running:
    frame += 1
    
    # RANK 0: Input handling
    if rank == 0:
        clock.tick(60)
        
        # Handle events
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                game_state['running'] = False
        
        # Handle left paddle input (W/S keys)
        keys = pygame.key.get_pressed()
        if keys[pygame.K_w] and game_state['left_paddle_y'] > 0:
            game_state['left_paddle_y'] -= PADDLE_SPEED
        if keys[pygame.K_s] and game_state['left_paddle_y'] < HEIGHT - PADDLE_HEIGHT:
            game_state['left_paddle_y'] += PADDLE_SPEED
        
        # Handle right paddle input (UP/DOWN arrow keys)
        if keys[pygame.K_UP] and game_state['right_paddle_y'] > 0:
            game_state['right_paddle_y'] -= PADDLE_SPEED
        if keys[pygame.K_DOWN] and game_state['right_paddle_y'] < HEIGHT - PADDLE_HEIGHT:
            game_state['right_paddle_y'] += PADDLE_SPEED
    
    # All processes must broadcast at the same time to avoid deadlock
    if rank == 0:
        input_data = {
            'left_paddle_y': game_state['left_paddle_y'],
            'right_paddle_y': game_state['right_paddle_y'],
            'running': game_state['running']
        }
    else:
        input_data = None
    input_data = comm.bcast(input_data, root=0)
    
    if rank != 0:
        game_state['left_paddle_y'] = input_data['left_paddle_y']
        game_state['running'] = input_data['running']
    
    # RANK 1: Physics (ball movement) - or rank 0 if only 1 process
    if size > 1 and rank == 1:
        game_state['ball_x'] += BALL_SPEED_X * game_state['ball_dir_x']
        game_state['ball_y'] += BALL_SPEED_Y * game_state['ball_dir_y']
        
        # Top/bottom collisions
        if game_state['ball_y'] <= 0 or game_state['ball_y'] >= HEIGHT - BALL_RADIUS:
            game_state['ball_dir_y'] *= -1
    elif size == 1 and rank == 0:
        # Single process: rank 0 handles physics too
        game_state['ball_x'] += BALL_SPEED_X * game_state['ball_dir_x']
        game_state['ball_y'] += BALL_SPEED_Y * game_state['ball_dir_y']
        
        # Top/bottom collisions
        if game_state['ball_y'] <= 0 or game_state['ball_y'] >= HEIGHT - BALL_RADIUS:
            game_state['ball_dir_y'] *= -1
    
    if size > 1:
        if rank == 1:
            physics_data = {
                'ball_x': game_state['ball_x'],
                'ball_y': game_state['ball_y'],
                'ball_dir_y': game_state['ball_dir_y']
            }
        else:
            physics_data = None
        physics_data = comm.bcast(physics_data, root=1)
        
        if rank != 1:
            game_state['ball_x'] = physics_data['ball_x']
            game_state['ball_y'] = physics_data['ball_y']
            game_state['ball_dir_y'] = physics_data['ball_dir_y']
    
    if rank != 1:
        game_state['ball_x'] = physics_data['ball_x']
        game_state['ball_y'] = physics_data['ball_y']
        game_state['ball_dir_y'] = physics_data['ball_dir_y']
    
    # RANK 2: Collision detection - or rank 0 if only 1-2 processes
    if size > 2 and rank == 2:
        # Left paddle collision
        if (game_state['ball_x'] - BALL_RADIUS <= 50 + PADDLE_WIDTH and
            game_state['left_paddle_y'] <= game_state['ball_y'] <= game_state['left_paddle_y'] + PADDLE_HEIGHT and
            game_state['ball_dir_x'] < 0):
            game_state['ball_dir_x'] *= -1
        
        # Right paddle collision
        if (game_state['ball_x'] + BALL_RADIUS >= WIDTH - 50 - PADDLE_WIDTH and
            game_state['right_paddle_y'] <= game_state['ball_y'] <= game_state['right_paddle_y'] + PADDLE_HEIGHT and
            game_state['ball_dir_x'] > 0):
            game_state['ball_dir_x'] *= -1
        
        # Scoring and reset
        if game_state['ball_x'] < 0:
            game_state['right_score'] += 1
            game_state['ball_x'] = WIDTH // 2
            game_state['ball_y'] = HEIGHT // 2
            game_state['ball_dir_x'] = 1
            game_state['ball_dir_y'] = 1
        
        if game_state['ball_x'] > WIDTH:
            game_state['left_score'] += 1
            game_state['ball_x'] = WIDTH // 2
            game_state['ball_y'] = HEIGHT // 2
            game_state['ball_dir_x'] = -1
            game_state['ball_dir_y'] = 1
    
    # Rank 2 broadcasts collision state (skip if only 1-2 processes)
    if size > 2:
        if rank == 2:
            collision_data = {
                'ball_dir_x': game_state['ball_dir_x'],
                'ball_x': game_state['ball_x'],
                'ball_y': game_state['ball_y'],
                'left_score': game_state['left_score'],
                'right_score': game_state['right_score']
            }
        else:
            collision_data = None
        collision_data = comm.bcast(collision_data, root=2)
        
        if rank != 2:
            game_state['ball_dir_x'] = collision_data['ball_dir_x']
            game_state['ball_x'] = collision_data['ball_x']
            game_state['ball_y'] = collision_data['ball_y']
            game_state['left_score'] = collision_data['left_score']
            game_state['right_score'] = collision_data['right_score']
    elif size <= 2 and rank == 0:
        # Single or 2-process mode: rank 0 handles collisions too
        # Left paddle collision
        if (game_state['ball_x'] - BALL_RADIUS <= 50 + PADDLE_WIDTH and
            game_state['left_paddle_y'] <= game_state['ball_y'] <= game_state['left_paddle_y'] + PADDLE_HEIGHT and
            game_state['ball_dir_x'] < 0):
            game_state['ball_dir_x'] *= -1
        
        # Right paddle collision
        if (game_state['ball_x'] + BALL_RADIUS >= WIDTH - 50 - PADDLE_WIDTH and
            game_state['right_paddle_y'] <= game_state['ball_y'] <= game_state['right_paddle_y'] + PADDLE_HEIGHT and
            game_state['ball_dir_x'] > 0):
            game_state['ball_dir_x'] *= -1
        
        # Scoring and reset
        if game_state['ball_x'] < 0:
            game_state['right_score'] += 1
            game_state['ball_x'] = WIDTH // 2
            game_state['ball_y'] = HEIGHT // 2
            game_state['ball_dir_x'] = 1
            game_state['ball_dir_y'] = 1
        
        if game_state['ball_x'] > WIDTH:
            game_state['left_score'] += 1
            game_state['ball_x'] = WIDTH // 2
            game_state['ball_y'] = HEIGHT // 2
            game_state['ball_dir_x'] = -1
            game_state['ball_dir_y'] = 1
    
    # RANK 3: AI (right paddle) - optional, only if 4+ processes
    if size >= 4 and rank == 3:
        # Right paddle is now user-controlled, so no AI needed
        pass
    elif size < 4 and rank == 0:
        # If only 3 processes, no AI needed since user controls right paddle
        pass
    
    # Rank 3 or 0 broadcasts AI state (no longer needed, but keep for compatibility)
    ai_rank = 3 if size >= 4 else 0
    if rank == ai_rank:
        ai_data = {'right_paddle_y': game_state['right_paddle_y']}
    else:
        ai_data = None
    ai_data = comm.bcast(ai_data, root=ai_rank)
    
    if rank != ai_rank:
        game_state['right_paddle_y'] = ai_data['right_paddle_y']
    
    # RANK 0: Rendering
    if rank == 0:
        window.fill(BLACK)
        
        # Draw paddles
        pygame.draw.rect(window, WHITE, (50, game_state['left_paddle_y'], PADDLE_WIDTH, PADDLE_HEIGHT))
        pygame.draw.rect(window, WHITE, (WIDTH - 50 - PADDLE_WIDTH, game_state['right_paddle_y'], PADDLE_WIDTH, PADDLE_HEIGHT))
        
        # Draw ball
        pygame.draw.circle(window, WHITE, (int(game_state['ball_x']), int(game_state['ball_y'])), BALL_RADIUS)
        
        # Draw center line
        for y in range(0, HEIGHT, 20):
            pygame.draw.line(window, WHITE, (WIDTH // 2, y), (WIDTH // 2, y + 10), 2)
        
        pygame.display.update()
        
        running = game_state['running']
    
    # Broadcast running status to all processes
    running = comm.bcast(running, root=0)

if rank == 0:
    pygame.quit()

MPI.Finalize()