extends Node2D
class_name AnimatedCreature

@export var creature_id: StringName = &"lion"
@export var sprite_sheet_path: String = "res://assets/creatures/lion_sheet.png"
@export var frame_size := Vector2i(384, 270)
@export var frames_per_row := 4

var sprite: AnimatedSprite2D
var shadow: Sprite2D
var state: StringName = &"idle"
var facing_right := true

func _ready() -> void:
	_build_animation_player()

func _build_animation_player() -> void:
	sprite = AnimatedSprite2D.new()
	sprite.name = "AnimatedSprite2D"
	sprite.centered = true
	sprite.texture_filter = CanvasItem.TEXTURE_FILTER_LINEAR
	add_child(sprite)

	var texture := load(sprite_sheet_path) as Texture2D
	if texture == null:
		push_warning("Sprite sheet missing for %s: %s" % [creature_id, sprite_sheet_path])
		return

	var frames := SpriteFrames.new()
	frames.remove_animation(&"default")
	_add_row_animation(frames, texture, &"idle", 0, 4, 5.0)
	_add_row_animation(frames, texture, &"walk", 1, 4, 10.0)
	_add_row_animation(frames, texture, &"run", 2, 4, 13.0)
	_add_row_animation(frames, texture, &"attack", 3, 4, 12.0)
	frames.set_animation_loop(&"attack", false)
	sprite.sprite_frames = frames
	sprite.play(state)

func _add_row_animation(frames: SpriteFrames, texture: Texture2D, animation_name: StringName, row: int, count: int, speed: float) -> void:
	frames.add_animation(animation_name)
	frames.set_animation_speed(animation_name, speed)
	frames.set_animation_loop(animation_name, animation_name != &"attack")
	for column in range(count):
		var atlas := AtlasTexture.new()
		atlas.atlas = texture
		atlas.region = Rect2i(column * frame_size.x, row * frame_size.y, frame_size.x, frame_size.y)
		frames.add_frame(animation_name, atlas)

func set_motion(moving: bool, sprinting: bool = false) -> void:
	if state == &"attack":
		return
	var next_state: StringName = &"run" if sprinting else (&"walk" if moving else &"idle")
	_set_state(next_state)

func play_attack() -> void:
	_set_state(&"attack")

func set_facing(right: bool) -> void:
	facing_right = right
	if sprite:
		sprite.flip_h = not right

func _set_state(next_state: StringName) -> void:
	if sprite == null or sprite.sprite_frames == null or not sprite.sprite_frames.has_animation(next_state):
		return
	if state == next_state and sprite.is_playing():
		return
	state = next_state
	sprite.play(state)
	if state == &"attack":
		sprite.animation_finished.connect(_on_attack_finished, CONNECT_ONE_SHOT)

func _on_attack_finished() -> void:
	if sprite and sprite.sprite_frames and sprite.sprite_frames.has_animation(&"idle"):
		state = &"idle"
		sprite.play(state)
