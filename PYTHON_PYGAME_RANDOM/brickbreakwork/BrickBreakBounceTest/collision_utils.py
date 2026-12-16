
def side_collision_return(object, obstacle):
    # Vector from obstacle to ball
    delta = object.position - obstacle.position
    
    # Calculate overlap on each axis
    x_overlap = (object.rect.width + obstacle.rect.width)/2 - abs(delta.x)
    y_overlap = (object.rect.height + obstacle.rect.height)/2 - abs(delta.y)
    
    # If x_overlap is smaller, we have a horizontal collision
    if x_overlap < y_overlap:
        return "right" if delta.x > 0 else "left"
    # Otherwise, we have a vertical collision
    else:
        return "top" if delta.y < 0 else "bottom"