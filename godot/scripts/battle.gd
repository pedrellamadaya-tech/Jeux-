extends Node2D

const WORLD := Vector2(1280.0, 720.0)
const PLAYER_COLOR := Color("#56b7db")
const ENEMY_COLOR := Color("#d96a50")
const GOLD := Color("#f3c96b")

var units: Array[Dictionary] = []
var player_castle_hp := 1000.0
var enemy_castle_hp := 1000.0
var energy := 100.0
var selected_creature := 0
var spawn_clock := 0.0
var battle_time := 0.0
var message := "TOUCHE LE TERRAIN POUR DEPLOYER UNE CREATURE"

const CREATURES := [
	{"name":"LION","cost":25,"hp":150.0,"speed":78.0,"damage":22.0,"range":48.0,"color":Color("#d99b43"),"kind":0},
	{"name":"TIGRE","cost":35,"hp":115.0,"speed":112.0,"damage":17.0,"range":44.0,"color":Color("#e87936"),"kind":1},
	{"name":"VIPERE","cost":30,"hp":82.0,"speed":70.0,"damage":13.0,"range":185.0,"color":Color("#71ad65"),"kind":2},
	{"name":"WYVERNE","cost":55,"hp":180.0,"speed":64.0,"damage":30.0,"range":210.0,"color":Color("#8e7bd1"),"kind":3}
]

func _ready() -> void:
	get_viewport().size_changed.connect(queue_redraw)
	_spawn_unit(0, false, 0.0)
	_spawn_unit(1, true, 0.0)
	_spawn_unit(2, false, 1.0)
	_spawn_unit(3, true, 1.0)
	set_process(true)

func _process(delta: float) -> void:
	var dt := minf(delta, 0.05)
	battle_time += dt
	energy = minf(100.0, energy + dt * 8.0)
	spawn_clock += dt
	if spawn_clock >= 3.8:
		spawn_clock = 0.0
		_spawn_unit(randi_range(0, 3), true, randf_range(-30.0, 30.0))
	_update_units(dt)
	queue_redraw()

func _update_units(dt: float) -> void:
	for i in range(units.size() - 1, -1, -1):
		var u: Dictionary = units[i]
		u.age += dt
		u.attack_timer = maxf(0.0, u.attack_timer - dt)
		u.hit_flash = maxf(0.0, u.hit_flash - dt)
		var target_index := _nearest_enemy(i)
		if target_index >= 0:
			var target: Dictionary = units[target_index]
			var direction := signf(float(target.x) - float(u.x))
			var distance := absf(float(target.x) - float(u.x))
			if distance > float(u.range) + 17.0:
				u.x += direction * float(u.speed) * dt
			elif u.attack_timer <= 0.0:
				target.hp = float(target.hp) - float(u.damage)
				target.hit_flash = 0.16
				u.attack_timer = 0.85 if int(u.kind) != 3 else 1.15
				u.attack_anim = 0.25
				if int(u.kind) >= 2:
					u.projectile = 0.22
				units[target_index] = target
		else:
			var castle_x := 1120.0 if bool(u.enemy) else 160.0
			var dir := signf(castle_x - float(u.x))
			u.x += dir * float(u.speed) * dt
			if absf(castle_x - float(u.x)) < float(u.range) + 20.0 and u.attack_timer <= 0.0:
				if bool(u.enemy):
					player_castle_hp = maxf(0.0, player_castle_hp - float(u.damage))
				else:
					enemy_castle_hp = maxf(0.0, enemy_castle_hp - float(u.damage))
				u.attack_timer = 1.0
		u.attack_anim = maxf(0.0, u.attack_anim - dt)
		u.projectile = maxf(0.0, u.projectile - dt)
		u.x = clampf(float(u.x), 95.0, 1185.0)
		units[i] = u
	for i in range(units.size() - 1, -1, -1):
		if float(units[i].hp) <= 0.0:
			units.remove_at(i)

func _nearest_enemy(index: int) -> int:
	var best := -1
	var best_distance := INF
	var own: Dictionary = units[index]
	for j in range(units.size()):
		if j == index or bool(units[j].enemy) == bool(own.enemy):
			continue
		var d := absf(float(units[j].x) - float(own.x))
		if d < best_distance:
			best_distance = d
			best = j
	if best_distance <= 245.0:
		return best
	return -1

func _spawn_unit(kind: int, enemy: bool, offset: float) -> void:
	var data: Dictionary = CREATURES[clampi(kind, 0, CREATURES.size() - 1)]
	units.append({
		"kind":kind,"enemy":enemy,"x":(1090.0 if enemy else 190.0) + offset,
		"y":randf_range(405.0, 535.0),"hp":float(data.hp),"max_hp":float(data.hp),
		"speed":float(data.speed),"damage":float(data.damage),"range":float(data.range),
		"color":data.color,"attack_timer":0.4,"attack_anim":0.0,"projectile":0.0,
		"hit_flash":0.0,"age":randf()
	})

func _input(event: InputEvent) -> void:
	if event is InputEventScreenTouch and event.pressed:
		_try_deploy(event.position)
	elif event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		_try_deploy(event.position)
	elif event is InputEventKey and event.pressed and event.keycode == KEY_ESCAPE:
		get_tree().paused = not get_tree().paused

func _try_deploy(screen_pos: Vector2) -> void:
	var p := get_viewport().get_canvas_transform().affine_inverse() * screen_pos
	if p.y >= 594.0 and p.y <= 700.0:
		var card_index := int(floor((p.x - 28.0) / 150.0))
		if card_index >= 0 and card_index < CREATURES.size() and p.x >= 28.0 + card_index * 150.0:
			selected_creature = card_index
			message = str(CREATURES[selected_creature].name) + " SELECTIONNE"
			return
	if p.y >= 555.0:
		return
	var data: Dictionary = CREATURES[selected_creature]
	if energy < float(data.cost):
		message = "ENERGIE INSUFFISANTE"
		return
	energy -= float(data.cost)
	_spawn_unit(selected_creature, false, randf_range(-24.0, 24.0))
	message = str(data.name) + " DEPLOYEE !"

func _draw() -> void:
	var w := WORLD.x
	# Sky and distant desert
	draw_rect(Rect2(0, 0, w, 720), Color("#d98e58"))
	draw_rect(Rect2(0, 0, w, 330), Color("#e9ae70"))
	draw_circle(Vector2(1030, 112), 54, Color("#f7d58a"))
	draw_colored_polygon(PackedVector2Array([Vector2(0,350),Vector2(180,220),Vector2(360,350),Vector2(560,235),Vector2(770,355),Vector2(1010,245),Vector2(1280,350),Vector2(1280,530),Vector2(0,530)]), Color("#bd7951"))
	draw_colored_polygon(PackedVector2Array([Vector2(0,420),Vector2(240,320),Vector2(470,420),Vector2(740,310),Vector2(1010,420),Vector2(1280,330),Vector2(1280,720),Vector2(0,720)]), Color("#d49a60"))
	# Ground with layered dunes
	draw_rect(Rect2(0, 390, w, 330), Color("#c98b4e"))
	for k in range(5):
		var yy := 430.0 + float(k) * 58.0
		draw_arc(Vector2(640, yy), 650 + k * 18, PI, TAU, 48, Color(0.78,0.48,0.27,0.18), 3.0)
	# Rocks and scrub
	for i in range(18):
		var x := fposmod(float(i) * 173.0 + 41.0, w)
		var y := 420.0 + fposmod(float(i) * 37.0, 220.0)
		draw_colored_polygon(PackedVector2Array([Vector2(x,y),Vector2(x+13,y-8),Vector2(x+25,y),Vector2(x+20,y+7),Vector2(x+3,y+8)]), Color("#9c6540"))
	# Castles
	_draw_castle(38, false, player_castle_hp)
	_draw_castle(1135, true, enemy_castle_hp)
	# Battle units sorted by depth
	var ordered := units.duplicate()
	ordered.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return float(a.y) < float(b.y))
	for u in ordered:
		_draw_creature(u)
	# HUD
	_draw_hud()

func _draw_castle(x: float, enemy: bool, hp: float) -> void:
	var wall := Color("#8c5940") if enemy else Color("#a56b43")
	var flag := ENEMY_COLOR if enemy else PLAYER_COLOR
	draw_rect(Rect2(x, 280, 108, 170), wall)
	draw_rect(Rect2(x-8, 255, 124, 42), Color("#d3a06a"))
	for i in range(4):
		draw_rect(Rect2(x-8 + i*34, 242, 20, 18), Color("#d3a06a"))
	draw_rect(Rect2(x+36, 350, 36, 100), Color("#4c332c"))
	draw_rect(Rect2(x+49, 350, 10, 100), Color("#2c2421"))
	draw_line(Vector2(x+55, 244), Vector2(x+55, 180), Color("#54382b"), 5)
	draw_colored_polygon(PackedVector2Array([Vector2(x+58,182),Vector2(x+105,197),Vector2(x+58,213)]), flag)
	_draw_bar(Vector2(x-4, 228), 116, 9, hp / 1000.0, Color("#6fbd68"))

func _draw_creature(u: Dictionary) -> void:
	var x := float(u.x)
	var y := float(u.y)
	var enemy := bool(u.enemy)
	var facing := -1.0 if enemy else 1.0
	var col: Color = u.color
	if enemy:
		col = col.darkened(0.12)
	var bob := sin(float(u.age) * 11.0) * 3.5
	var stride := sin(float(u.age) * 17.0) * 8.0
	var body := Vector2(x, y + bob)
	# Shadow
	draw_ellipse(body + Vector2(0, 15), Vector2(31, 8), Color(0.25,0.14,0.09,0.28))
	# Wings on wyvern
	if int(u.kind) == 3:
		var flap := sin(float(u.age) * 13.0) * 20.0
		draw_colored_polygon(PackedVector2Array([body+Vector2(-4*facing,-8),body+Vector2(-22*facing,-34-flap),body+Vector2(8*facing,-20),body+Vector2(17*facing,-3)]), col.darkened(0.25))
	# Legs animated
	for leg in range(4):
		var lx := (float(leg % 2) - 0.5) * 22.0
		var phase := stride if leg % 2 == 0 else -stride
		draw_line(body+Vector2(lx,4), body+Vector2(lx+phase*0.35,18), col.darkened(0.28), 5.0)
	# Main body and head
	draw_ellipse(body, Vector2(25, 15) if int(u.kind) != 2 else Vector2(30, 8), col)
	draw_circle(body + Vector2(20*facing,-9), 11, col.lightened(0.08))
	draw_circle(body + Vector2(23*facing,-12), 2.5, Color("#fff0c4"))
	draw_circle(body + Vector2(24*facing,-12), 1.2, Color("#211b18"))
	# Tail / serpent body
	if int(u.kind) == 2:
		for s in range(1, 5):
			var wave := sin(float(u.age)*8.0 - float(s)*0.7)*7.0
			draw_circle(body+Vector2(-float(s)*11.0,wave), 7.0-float(s)*0.7, col.darkened(0.08))
	elif int(u.kind) == 0:
		draw_line(body+Vector2(-22,0), body+Vector2(-36,-12+sin(float(u.age)*9.0)*5.0), col.darkened(0.15), 5)
	if float(u.attack_anim) > 0.0:
		draw_arc(body+Vector2(15*facing,-4), 26, -1.1, 1.1, 16, GOLD, 3.0)
	if float(u.projectile) > 0.0:
		draw_circle(body+Vector2(34*facing,-18), 7, Color("#e9edaa"))
	if float(u.hit_flash) > 0.0:
		draw_circle(body, 30, Color(1,0.9,0.8,0.25))
	_draw_bar(body+Vector2(-22,-32), 44, 5, float(u.hp)/float(u.max_hp), Color("#72ce68"))

func _draw_hud() -> void:
	# Top battle HUD
	draw_rect(Rect2(0,0,1280,76), Color(0.12,0.09,0.08,0.88))
	draw_string(ThemeDB.fallback_font, Vector2(32,29), "FORTERESSE ALLIEE", HORIZONTAL_ALIGNMENT_LEFT, -1, 15, PLAYER_COLOR)
	_draw_bar(Vector2(32,40), 330, 13, player_castle_hp/1000.0, PLAYER_COLOR)
	draw_string(ThemeDB.fallback_font, Vector2(918,29), "FORTERESSE ENNEMIE", HORIZONTAL_ALIGNMENT_LEFT, -1, 15, ENEMY_COLOR)
	_draw_bar(Vector2(918,40), 330, 13, enemy_castle_hp/1000.0, ENEMY_COLOR)
	draw_string(ThemeDB.fallback_font, Vector2(572,31), "BEASTFRONT", HORIZONTAL_ALIGNMENT_CENTER, -1, 22, GOLD)
	# Bottom card bar
	draw_rect(Rect2(0,555,1280,165), Color(0.10,0.08,0.07,0.94))
	draw_string(ThemeDB.fallback_font, Vector2(28,582), "ENERGIE  " + str(roundi(energy)) + " / 100", HORIZONTAL_ALIGNMENT_LEFT, -1, 16, GOLD)
	_draw_bar(Vector2(210,568), 180, 10, energy/100.0, GOLD)
	for i in range(4):
		var rect := Rect2(28+i*150, 594, 132, 104)
		draw_rect(rect, Color("#47352d") if selected_creature != i else Color("#755334"), true)
		draw_rect(rect, GOLD if selected_creature == i else Color("#8d7156"), false, 2.0, true)
		var data: Dictionary = CREATURES[i]
		draw_circle(Vector2(rect.position.x+30,rect.position.y+38), 16, data.color)
		draw_string(ThemeDB.fallback_font, Vector2(rect.position.x+55,rect.position.y+34), str(data.name), HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color.WHITE)
		draw_string(ThemeDB.fallback_font, Vector2(rect.position.x+55,rect.position.y+58), str(data.cost)+" EN", HORIZONTAL_ALIGNMENT_LEFT, -1, 12, GOLD)
		draw_string(ThemeDB.fallback_font, Vector2(rect.position.x+12,rect.position.y+88), "PV "+str(roundi(float(data.hp)))+"  ATQ "+str(roundi(float(data.damage))), HORIZONTAL_ALIGNMENT_LEFT, -1, 10, Color("#e8d7c4"))
	draw_string(ThemeDB.fallback_font, Vector2(660,640), message, HORIZONTAL_ALIGNMENT_LEFT, 540, 14, Color("#f0d9b7"))

func _draw_bar(pos: Vector2, width: float, height: float, ratio: float, fill: Color) -> void:
	draw_rect(Rect2(pos, Vector2(width,height)), Color("#332a25"), true, height*0.45)
	draw_rect(Rect2(pos, Vector2(width*clampf(ratio,0.0,1.0),height)), fill, true, height*0.45)

func draw_ellipse(center: Vector2, radius: Vector2, color: Color) -> void:
	draw_colored_polygon(_ellipse_points(center, radius), color)

func _ellipse_points(center: Vector2, radius: Vector2) -> PackedVector2Array:
	var points := PackedVector2Array()
	for i in range(20):
		var a := TAU * float(i) / 20.0
		points.append(center + Vector2(cos(a)*radius.x, sin(a)*radius.y))
	return points
