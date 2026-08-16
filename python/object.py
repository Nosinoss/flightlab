import sys
import math
from pyray import draw_model_ex, RED, gen_mesh_cube, load_model_from_mesh

try:
    sys.path.append("build")
    from drone_sim import RigidBody, Vector3
except ModuleNotFoundError:
    print("Could not import drone_sim")
    exit()


def quaternion_to_axis_angle(quaternion):
    w = quaternion.w
    x = quaternion.x
    y = quaternion.y
    z = quaternion.z

    magnitude = math.sqrt(w**2 + x**2 + y**2 + z**2)

    w /= magnitude
    x /= magnitude
    y /= magnitude
    z /= magnitude

    angle = 2.0 * math.acos(max(-1.0, min(1.0, w)))
    s = math.sqrt(1.0 - w**2)

    # Almost no rotation at all
    if s < 1e-6:
        axis = (1.0, 0.0, 0.0)
    else:
        axis = (x / s, y / s, z / s)
    return axis, math.degrees(angle)


class Object:
    def __init__(self, startpos: tuple) -> None:
        start_vec = Vector3(startpos[0], startpos[1], startpos[2])
        cube = gen_mesh_cube(1.0, 1.0, 1.0)
        self.model = load_model_from_mesh(cube)
        self.body = RigidBody(start_vec, 1.0)

    def update(self, dt: float) -> None:
        self.body.step(dt)

    def draw(self) -> None:
        pos = []
        pos.append(self.body.position.x)
        pos.append(self.body.position.y)
        pos.append(self.body.position.z)

        axis, angle = quaternion_to_axis_angle(self.body.orientation)
        draw_model_ex(
            self.model,
            pos,
            axis,
            angle,
            (1.0, 1.0, 1.0),
            RED,
        )
