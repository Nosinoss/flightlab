import sys
from pyray import (
    BLACK,
    BLUE,
    WHITE,
    YELLOW,
    draw_cylinder_ex,
    draw_line_3d,
    draw_line_bezier,
    draw_model_ex,
    RED,
    load_model,
)

try:
    sys.path.append("build")
    from drone_sim import RigidBody, Vector3
except ModuleNotFoundError:
    print("Could not import drone_sim")
    exit()


class Object:
    def __init__(self, startpos: tuple) -> None:
        start_vec = Vector3(startpos[0], startpos[1], startpos[2])
        self.model = load_model("drone.obj")
        self.body = RigidBody(start_vec, 1.0)
        self.position_list = []

    def update(self, dt: float) -> None:
        self.body.step(dt)

    def draw_position_trail(self) -> None:
        n = len(self.position_list)
        if n > 1000:
            self.position_list.pop(0)

        if n < 2 or n % 2 != 0:
            return
        for i in range(n - 1):
            draw_line_3d(self.position_list[i], self.position_list[i + 1], BLACK)

    def draw_force_arrows(self) -> None:
        pos = self.body.get_pos()

        # To scale the force arrows so as they are not unit lenght
        draw_cylinder_ex(pos, self.body.get_axis_x(), 0.005, 0.005, 8, BLUE)
        draw_cylinder_ex(pos, self.body.get_axis_y(), 0.005, 0.005, 8, RED)
        draw_cylinder_ex(pos, self.body.get_axis_z(), 0.005, 0.005, 8, YELLOW)

    def draw(self) -> None:
        pos = self.body.get_pos()
        self.position_list.append(pos)
        rotation_axis = self.body.orientation.get_axis()
        angle = self.body.orientation.get_angle()
        self.draw_position_trail()
        self.draw_force_arrows()
        draw_model_ex(
            self.model,
            pos,
            rotation_axis,
            angle,
            (0.1, 0.1, 0.1),
            WHITE,
        )
