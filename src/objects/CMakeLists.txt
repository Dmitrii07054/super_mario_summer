target_sources(${PROJECT_NAME}
	PRIVATE
		full_box.cpp
		enemy.cpp
		mario.cpp
		money.cpp
		flying_enemy.cpp
		jumping_enemy.cpp
		moving_platform.cpp
		grade5.cpp
		grade2.cpp
		grade_box5.cpp
		grade_box2.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
)
