from object import Object
from renderer import World

if __name__ == "__main__":
    world = World()
    drone = Object((0, 1.0, 0))
    world.add_object(drone)

    world.run()
