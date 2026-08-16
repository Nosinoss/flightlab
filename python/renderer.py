import pyray as pr
from settings import WORLD_SIZE, WINDOW_WIDTH, WINDOW_HEIGHT
from object import Object


class World:
    def __init__(self) -> None:
        pr.init_window(WINDOW_WIDTH, WINDOW_HEIGHT, "whacky_drone_sim")
        pr.disable_cursor()
        self.import_assets()
        self.objects = []

        # Camera stuff
        self.camera = pr.Camera3D()
        self.camera.position = pr.Vector3(2.0, 1.0, 0)
        self.camera.target = pr.Vector3(0.0, 1.0, 0.0)
        self.camera.up = pr.Vector3(0, 1, 0)
        self.camera.fovy = 80
        self.camera.projection = pr.CAMERA_PERSPECTIVE

    def import_assets(self) -> None:
        pass

    def update(self) -> None:
        dt = pr.get_frame_time()

        for obj in self.objects:
            obj.update(dt)

        pr.update_camera(self.camera, pr.CAMERA_FIRST_PERSON)

    def draw(self) -> None:
        pr.clear_background(pr.SKYBLUE)
        pr.begin_drawing()
        pr.draw_fps(10, 10)

        # drawing of stuff
        pr.begin_mode_3d(self.camera)
        pr.draw_grid(WORLD_SIZE, 1.0)
        pr.draw_plane(pr.Vector3(), pr.Vector2(WORLD_SIZE, WORLD_SIZE), pr.WHITE)

        for obj in self.objects:
            obj.draw()

        pr.end_mode_3d()
        pr.end_drawing()

    def add_object(self, obj: Object) -> None:
        self.objects.append(obj)

    def run(self) -> None:
        while not pr.window_should_close():
            self.update()
            self.draw()
        pr.close_window()
