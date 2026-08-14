import sys
from pyray import draw_sphere, RED

try:
    sys.path.append("build")
    from drone_sim import RigidBody, Vector3
except ModuleNotFoundError:
    print("Could not import drone_sim")
    exit()


class Object:
    def __init__(self, startpos: tuple) -> None:
        start_vec = Vector3(startpos[0], startpos[1], startpos[2])

        self.body = RigidBody(start_vec, 1.0)

    def update(self, dt: float) -> None:
        self.body.step(dt)

    def draw(self) -> None:
        pos = []
        pos.append(self.body.pos.x)
        pos.append(self.body.pos.y)
        pos.append(self.body.pos.z)

        draw_sphere(pos, 1.0, RED)
