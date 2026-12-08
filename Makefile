CXX ?= g++
ARCH ?= native
WARN = -Wall -Wextra -Wpedantic -ffp-contract=off
CXXFLAGS ?= -O2 -std=c++17
SDLFLAGS = $(shell pkg-config --cflags sdl2)
SDLLIBS = $(shell pkg-config --libs sdl2 gl)
# No -march=native: builds must never inherit the build host's instruction set.
# Native 32-bit Void: make ARCH=i686
# Cross/multilib builds: provide a suitable PKG_CONFIG_LIBDIR if needed.
ifeq ($(ARCH),i686)
  ARCHFLAGS = -m32 -march=i686 -mtune=atom -msse2 -mfpmath=sse
  SUFFIX = -i686
else
  ARCHFLAGS =
  SUFFIX =
endif
.PHONY: all test clean assets
all: bin/voyager-native$(SUFFIX)
bin/voyager-native$(SUFFIX): $(wildcard src/*.hpp) src/thermoxite.hpp src/pc_guide.hpp src/pack_pointer.hpp src/pc_controls.hpp src/sdl_pad.hpp src/field_book.hpp src/field_book_ui.hpp src/field_book_data.hpp src/field_book_audio_data.hpp src/action_sound.hpp src/action_audio_data.hpp src/sail.hpp src/sail_art.hpp src/sail_state.hpp src/prairie.hpp src/prairie_art.hpp src/prairie_state.hpp src/main.cpp src/cave_relief.hpp src/cave_relief_renderer.hpp src/lighting.hpp src/lighting_renderer.hpp src/lighting_audio_data.hpp src/weather.hpp src/exposure.hpp src/cultivation.hpp src/ecology.hpp src/vegetation_tool.hpp src/core.hpp src/actor_feedback.hpp src/foley_audio.hpp src/foley_data.hpp src/lighting_audio_data.hpp src/field_sound.hpp src/state.hpp src/actor_feedback.hpp src/planet_identity.hpp src/assets.hpp src/quality.hpp src/strata.hpp src/strata_fields.hpp src/world_generation.hpp src/generation_reference.hpp src/scenery.hpp src/visual_data.hpp src/visual_renderer.hpp src/atmosphere.hpp src/eva_art.hpp src/tool_art.hpp src/drill.hpp src/inventory.hpp src/inventory_data.hpp src/harvest.hpp src/pack_ui.hpp src/cargo.hpp src/ship_surface.hpp src/ship_access.hpp src/ship_access_state.hpp src/ship_cabin.hpp src/ship_cabin_data.hpp src/ship_art.hpp src/ship_body_data.hpp src/landscape.hpp src/tree_art.hpp src/frontend.hpp src/startup_audio.hpp src/foley_audio.hpp src/foley_data.hpp src/lighting_audio_data.hpp src/startup_film.hpp src/startup_canvas.hpp src/startup_state.hpp src/startup_data.hpp src/save_repository.hpp src/slots_ui.hpp src/settings_ui.hpp src/wind_audio.hpp src/world_view.hpp src/world_generation.hpp src/generation_reference.hpp src/save_exchange.hpp src/web_save.hpp src/web_json.hpp src/web_items.hpp src/transfer_ui.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) src/main.cpp -o $@ $(SDLLIBS) -lz
bin/core-tests$(SUFFIX): tests/core_tests.cpp src/core.hpp src/state.hpp src/actor_feedback.hpp src/quality.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/core_tests.cpp -o $@
bin/visual-tests$(SUFFIX): tests/visual_tests.cpp src/strata.hpp src/strata_fields.hpp src/world_generation.hpp src/generation_reference.hpp src/visual_data.hpp src/core.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/visual_tests.cpp -o $@
bin/startup-tests$(SUFFIX): tests/startup_tests.cpp src/startup_state.hpp src/startup_audio.hpp src/foley_audio.hpp src/foley_data.hpp src/lighting_audio_data.hpp src/startup_data.hpp src/state.hpp src/actor_feedback.hpp src/wind_audio.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/startup_tests.cpp -o $@ $(SDLLIBS)
bin/save-tests$(SUFFIX): tests/save_tests.cpp src/state.hpp src/actor_feedback.hpp src/save_repository.hpp src/core.hpp src/save_exchange.hpp src/web_save.hpp src/web_json.hpp src/web_items.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/save_tests.cpp -o $@
bin/settings-tests$(SUFFIX): tests/settings_tests.cpp src/settings_ui.hpp src/state.hpp src/actor_feedback.hpp src/startup_audio.hpp src/foley_audio.hpp src/foley_data.hpp src/lighting_audio_data.hpp src/wind_audio.hpp src/world_view.hpp src/startup_data.hpp src/slots_ui.hpp src/save_repository.hpp src/save_exchange.hpp src/web_save.hpp src/web_json.hpp src/web_items.hpp src/quality.hpp src/startup_canvas.hpp src/scenery.hpp src/core.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/settings_tests.cpp -o $@ $(SDLLIBS)
bin/exchange-tests$(SUFFIX): tests/exchange_tests.cpp src/save_repository.hpp src/state.hpp src/actor_feedback.hpp src/save_exchange.hpp src/web_save.hpp src/web_json.hpp src/web_items.hpp src/transfer_ui.hpp src/slots_ui.hpp src/startup_canvas.hpp src/core.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/exchange_tests.cpp -o $@
bin/web-save-tests$(SUFFIX): tests/web_save_tests.cpp src/web_save.hpp src/web_json.hpp src/web_items.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/web_save_tests.cpp -o $@
bin/generation-tests$(SUFFIX): tests/generation_tests.cpp src/world_generation.hpp src/generation_reference.hpp src/core.hpp src/state.hpp src/actor_feedback.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/generation_tests.cpp -o $@
bin/terrain-fields-tests$(SUFFIX): tests/terrain_fields_tests.cpp src/strata.hpp src/strata_fields.hpp src/world_generation.hpp src/generation_reference.hpp src/core.hpp src/visual_data.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/terrain_fields_tests.cpp -o $@
bin/landscape-cache-tests$(SUFFIX): tests/landscape_cache_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/landscape_cache_tests.cpp -o $@ $(SDLLIBS) -lz
bin/landscape-tests$(SUFFIX): tests/landscape_tests.cpp src/landscape.hpp src/strata.hpp src/strata_fields.hpp src/world_generation.hpp src/generation_reference.hpp src/core.hpp src/visual_data.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/landscape_tests.cpp -o $@ -lz
bin/tree-tests$(SUFFIX): tests/tree_tests.cpp src/tree_art.hpp src/landscape.hpp src/strata.hpp src/strata_fields.hpp src/world_generation.hpp src/generation_reference.hpp src/core.hpp src/visual_data.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/tree_tests.cpp -o $@ -lz
bin/startup-compositor-tests$(SUFFIX): tests/startup_compositor_tests.cpp src/startup_canvas.hpp reference/startup-compositor-0.11.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/startup_compositor_tests.cpp -o $@ -lz
bin/startup-benchmark$(SUFFIX): tools/startup_benchmark.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tools/startup_benchmark.cpp -o $@ $(SDLLIBS) -lz
bin/atmosphere-tests$(SUFFIX): tests/atmosphere_tests.cpp src/atmosphere.hpp src/scenery.hpp src/strata.hpp src/core.hpp src/visual_data.hpp src/quality.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/atmosphere_tests.cpp -o $@ -lz
bin/planet-save-tests$(SUFFIX): tests/planet_save_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/planet_save_tests.cpp -o $@
bin/eva-gl-tests$(SUFFIX): tests/eva_gl_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/eva_gl_tests.cpp -o $@ $(SDLLIBS) -lz
bin/eva-tests$(SUFFIX): tests/eva_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/eva_tests.cpp -o $@ -lz
bin/inventory-gl-tests$(SUFFIX): tests/inventory_gl_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/inventory_gl_tests.cpp -o $@ $(SDLLIBS) -lz
bin/inventory-tests$(SUFFIX): tests/inventory_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/inventory_tests.cpp -o $@ -lz
bin/drill-gl-tests$(SUFFIX): tests/drill_gl_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/drill_gl_tests.cpp -o $@ $(SDLLIBS) -lz
bin/drill-tests$(SUFFIX): tests/drill_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/drill_tests.cpp -o $@ -lz
bin/cargo-tests$(SUFFIX): tests/cargo_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/cargo_tests.cpp -o $@ -lz
bin/cargo-gl-tests$(SUFFIX): tests/cargo_gl_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/cargo_gl_tests.cpp -o $@ $(SDLLIBS) -lz
bin/ship-surface-tests$(SUFFIX): tests/ship_surface_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/ship_surface_tests.cpp -o $@ -lz
bin/ship-surface-gl-tests$(SUFFIX): tests/ship_surface_gl_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/ship_surface_gl_tests.cpp -o $@ $(SDLLIBS) -lz
bin/ship-access-tests$(SUFFIX): tests/ship_access_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/ship_access_tests.cpp -o $@ -lz
bin/ship-access-demo$(SUFFIX): tools/ship_access_demo.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tools/ship_access_demo.cpp -o $@ $(SDLLIBS) -lz
test: bin/relief-tests$(SUFFIX) bin/lighting-tests$(SUFFIX) bin/feedback-tests$(SUFFIX) bin/weather-tests$(SUFFIX) bin/cultivation-tests$(SUFFIX) bin/ecology-tests$(SUFFIX) bin/pack-cargo-tests$(SUFFIX) bin/ship-access-save-tests$(SUFFIX) bin/ship-access-tests$(SUFFIX) bin/ship-surface-tests$(SUFFIX) bin/cargo-tests$(SUFFIX) bin/inventory-tests$(SUFFIX) bin/drill-tests$(SUFFIX) bin/eva-tests$(SUFFIX) bin/planet-save-tests$(SUFFIX) bin/atmosphere-tests$(SUFFIX) bin/startup-benchmark$(SUFFIX) bin/startup-compositor-tests$(SUFFIX) bin/tree-tests$(SUFFIX) bin/landscape-tests$(SUFFIX) bin/core-tests$(SUFFIX) bin/visual-tests$(SUFFIX) bin/startup-tests$(SUFFIX) bin/save-tests$(SUFFIX) bin/settings-tests$(SUFFIX) bin/exchange-tests$(SUFFIX) bin/web-save-tests$(SUFFIX) bin/generation-tests$(SUFFIX) bin/terrain-fields-tests$(SUFFIX)
	./bin/relief-tests$(SUFFIX)
	./bin/lighting-tests$(SUFFIX)
	./bin/feedback-tests$(SUFFIX)
	./bin/weather-tests$(SUFFIX)
	./bin/cultivation-tests$(SUFFIX)
	./bin/ecology-tests$(SUFFIX)
	./bin/pack-cargo-tests$(SUFFIX)
	./bin/ship-access-save-tests$(SUFFIX)
	./bin/ship-access-tests$(SUFFIX)
	./bin/ship-surface-tests$(SUFFIX)
	./bin/cargo-tests$(SUFFIX)
	./bin/inventory-tests$(SUFFIX)
	./bin/drill-tests$(SUFFIX)
	./bin/eva-tests$(SUFFIX)
	./bin/planet-save-tests$(SUFFIX)
	./bin/atmosphere-tests$(SUFFIX)
	python3 tests/startup_frames.py ./bin/startup-benchmark$(SUFFIX)
	./bin/startup-compositor-tests$(SUFFIX)
	./bin/tree-tests$(SUFFIX)
	./bin/landscape-tests$(SUFFIX)
	./bin/core-tests$(SUFFIX)
	./bin/visual-tests$(SUFFIX)
	./bin/startup-tests$(SUFFIX)
	./bin/save-tests$(SUFFIX)
	./bin/settings-tests$(SUFFIX)
	./bin/exchange-tests$(SUFFIX)
	./bin/web-save-tests$(SUFFIX)
	./bin/generation-tests$(SUFFIX)
	./bin/terrain-fields-tests$(SUFFIX)
assets:
	node --experimental-vm-modules tools/export_relief.cjs
	node --experimental-vm-modules tools/export_ship_surface.cjs
	node --experimental-vm-modules tools/export_inventory.cjs
	node --experimental-vm-modules tools/export_cargo.cjs
	node --experimental-vm-modules tools/export_pack_cargo.cjs
	node --experimental-vm-modules tools/export_ecology.cjs
	node --experimental-vm-modules tools/export_cultivation.cjs
	node --experimental-vm-modules tools/export_weather.cjs
	node --experimental-vm-modules tools/export_feedback.cjs
	node --experimental-vm-modules tools/export_lighting.cjs
	node --experimental-vm-modules tools/export_drill.cjs
	node --experimental-vm-modules tools/export_eva.cjs
	node --experimental-vm-modules tools/export_reference.cjs reference/original-1.6.7
	python3 tools/build_assets.py
	node --experimental-vm-modules tools/export_visual.cjs reference/original-1.6.7
	python3 tools/build_visual.py
	node --experimental-vm-modules tools/export_startup.cjs
	python3 tools/build_startup.py
	node --experimental-vm-modules tools/export_settings.cjs
	node --experimental-vm-modules tools/export_save_bank.cjs
	node --experimental-vm-modules tools/export_web_contract.cjs
	node --experimental-vm-modules tools/export_generation.cjs
	node --experimental-vm-modules tools/export_terrain_fields.cjs
	node --experimental-vm-modules tools/export_landscape.cjs
	node --experimental-vm-modules tools/export_trees.cjs
	node --experimental-vm-modules tools/export_atmosphere.cjs
clean:
	rm -f bin/relief-tests bin/relief-tests-i686 bin/relief-game-tests bin/relief-game-tests-i686
	rm -f bin/lighting-tests bin/lighting-tests-i686 bin/lighting-game-tests bin/lighting-game-tests-i686
	rm -f bin/feedback-tests bin/feedback-tests-i686 bin/feedback-game-tests bin/feedback-game-tests-i686
	rm -f bin/weather-tests bin/weather-tests-i686 bin/weather-game-tests bin/weather-game-tests-i686
	rm -f bin/cultivation-tests bin/cultivation-tests-i686 bin/cultivation-game-tests bin/cultivation-game-tests-i686
	rm -f bin/ecology-tests bin/ecology-tests-i686 bin/ecology-game-tests bin/ecology-game-tests-i686
	rm -f bin/pack-cargo-tests bin/pack-cargo-tests-i686 bin/cabin-cargo-game-tests bin/cabin-cargo-game-tests-i686
	rm -f bin/ship-access-save-tests bin/ship-access-save-tests-i686 bin/ship-access-game-tests bin/ship-access-game-tests-i686
	rm -f bin/eva-gl-tests bin/eva-gl-tests-i686 bin/eva-tests bin/eva-tests-i686 bin/planet-save-tests bin/planet-save-tests-i686 bin/atmosphere-tests bin/atmosphere-tests-i686 bin/startup-benchmark bin/startup-benchmark-i686 bin/startup-compositor-tests bin/startup-compositor-tests-i686 bin/tree-tests bin/tree-tests-i686 bin/landscape-cache-tests bin/landscape-cache-tests-i686 bin/landscape-tests bin/landscape-tests-i686 bin/voyager-native bin/voyager-native-i686 bin/core-tests bin/core-tests-i686 bin/visual-tests bin/visual-tests-i686 bin/startup-tests bin/startup-tests-i686 bin/save-tests bin/save-tests-i686 bin/settings-tests bin/settings-tests-i686 bin/exchange-tests bin/exchange-tests-i686 bin/web-save-tests bin/web-save-tests-i686 bin/generation-tests bin/generation-tests-i686 bin/terrain-fields-tests bin/terrain-fields-tests-i686

# Header-only modules: ensure indirect identity/generator edits also rebuild consumers.
$(addprefix bin/,$(addsuffix $(SUFFIX),core-tests visual-tests startup-tests save-tests settings-tests exchange-tests generation-tests terrain-fields-tests landscape-tests tree-tests atmosphere-tests)): $(wildcard src/*.hpp)

bin/render-pipeline-tests$(SUFFIX): tests/render_pipeline_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/render_pipeline_tests.cpp -o $@ $(SDLLIBS) -lz

bin/ship-cabin-tests$(SUFFIX): tests/ship_cabin_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/ship_cabin_tests.cpp -o $@ -lz

bin/ship-cabin-gl-tests$(SUFFIX): tests/ship_cabin_gl_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/ship_cabin_gl_tests.cpp -o $@ $(SDLLIBS) -lz

bin/ship-access-save-tests$(SUFFIX): tests/ship_access_save_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/ship_access_save_tests.cpp -o $@ -lz

bin/ship-access-game-tests$(SUFFIX): tests/ship_access_game_tests.cpp src/main.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/ship_access_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/pack-cargo-tests$(SUFFIX): tests/pack_cargo_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/pack_cargo_tests.cpp -o $@ -lz

bin/cabin-cargo-game-tests$(SUFFIX): tests/cabin_cargo_game_tests.cpp src/main.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/cabin_cargo_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/ecology-tests$(SUFFIX): tests/ecology_tests.cpp tests/ecology_fixture.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/ecology_tests.cpp -o $@ -lz

bin/ecology-game-tests$(SUFFIX): tests/ecology_game_tests.cpp tests/ecology_fixture.hpp src/main.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/ecology_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/cultivation-tests$(SUFFIX): tests/cultivation_tests.cpp tests/cultivation_fixture.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/cultivation_tests.cpp -o $@ -lz

bin/cultivation-game-tests$(SUFFIX): tests/cultivation_game_tests.cpp tests/cultivation_fixture.hpp src/main.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/cultivation_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/weather-tests$(SUFFIX): tests/weather_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/weather_tests.cpp -o $@ -lz

bin/weather-game-tests$(SUFFIX): tests/weather_game_tests.cpp src/main.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/weather_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/feedback-tests$(SUFFIX): tests/feedback_tests.cpp tests/cultivation_fixture.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/feedback_tests.cpp -o $@ -lz

bin/feedback-game-tests$(SUFFIX): tests/feedback_game_tests.cpp tests/cultivation_fixture.hpp src/main.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/feedback_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/lighting-tests$(SUFFIX): tests/lighting_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/lighting_tests.cpp -o $@ -lz
bin/lighting-game-tests$(SUFFIX): tests/lighting_game_tests.cpp tests/cultivation_fixture.hpp src/main.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/lighting_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/relief-tests$(SUFFIX): tests/relief_tests.cpp tests/cultivation_fixture.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/relief_tests.cpp -o $@ -lz
bin/relief-game-tests$(SUFFIX): tests/relief_game_tests.cpp src/main.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/relief_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/prairie-tests$(SUFFIX): tests/prairie_tests.cpp tests/prairie_fixture.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/prairie_tests.cpp -o $@ -lz
bin/prairie-game-tests$(SUFFIX): tests/prairie_game_tests.cpp tests/prairie_fixture.hpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/prairie_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/sails-tests$(SUFFIX): tests/sails_tests.cpp tests/sails_fixture.hpp tests/prairie_fixture.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/sails_tests.cpp -o $@ -lz
bin/sails-game-tests$(SUFFIX): tests/sails_game_tests.cpp tests/sails_fixture.hpp tests/prairie_fixture.hpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/sails_game_tests.cpp -o $@ $(SDLLIBS) -lz
bin/action-sound-tests$(SUFFIX): tests/action_sound_tests.cpp tests/sails_fixture.hpp tests/prairie_fixture.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/action_sound_tests.cpp -o $@ $(SDLLIBS) -lz
bin/action-sound-game-tests$(SUFFIX): tests/action_sound_game_tests.cpp tests/sails_fixture.hpp tests/prairie_fixture.hpp tests/ecology_fixture.hpp tests/cultivation_fixture.hpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/action_sound_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/field-book-tests$(SUFFIX): tests/field_book_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz
bin/field-book-game-tests$(SUFFIX): tests/field_book_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz

bin/pc-controls-tests$(SUFFIX): tests/pc_controls_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz
bin/pc-controls-game-tests$(SUFFIX): tests/pc_controls_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz

bin/pack-pointer-tests$(SUFFIX): tests/pack_pointer_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz
bin/pack-pointer-game-tests$(SUFFIX): tests/pack_pointer_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz

bin/pc-guide-tests$(SUFFIX): tests/pc_guide_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/pc_guide_tests.cpp -o $@ -lz
bin/pc-guide-game-tests$(SUFFIX): tests/pc_guide_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/pc_guide_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/thermoxite-tests$(SUFFIX): tests/thermoxite_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/thermoxite_tests.cpp -o $@
bin/thermoxite-game-tests$(SUFFIX): tests/thermoxite_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/thermoxite_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/water-tests$(SUFFIX): tests/water_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/water_tests.cpp -o $@ -lz
bin/water-game-tests$(SUFFIX): tests/water_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/water_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/frost-tests$(SUFFIX): tests/frost_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/frost_tests.cpp -o $@ -lz
bin/frost-game-tests$(SUFFIX): tests/frost_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/frost_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/recovery-tests$(SUFFIX): tests/recovery_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz
bin/recovery-game-tests$(SUFFIX): tests/recovery_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz

bin/lava-tests$(SUFFIX): tests/lava_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/lava_tests.cpp -o $@ -lz
bin/lava-game-tests$(SUFFIX): tests/lava_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/lava_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/scorch-tests$(SUFFIX): tests/scorch_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/scorch_tests.cpp -o $@ -lz
bin/scorch-game-tests$(SUFFIX): tests/scorch_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/scorch_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/combat-tests$(SUFFIX): tests/combat_tests.cpp $(wildcard src/*.hpp)
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $< -o $@ -lz
bin/combat-game-tests$(SUFFIX): tests/combat_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz

bin/patrol-tests$(SUFFIX): tests/patrol_tests.cpp $(wildcard src/*.hpp)
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $< -o $@ -lz
bin/patrol-game-tests$(SUFFIX): tests/patrol_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz

bin/pocket-tests$(SUFFIX): tests/pocket_tests.cpp $(wildcard src/*.hpp)
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $< -o $@ -lz
bin/pocket-game-tests$(SUFFIX): tests/pocket_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) $< -o $@ $(SDLLIBS) -lz

#047 staged catalogue danger policy and physical meadow-watch core (not enabled in App).
bin/meadow-watch-tests$(SUFFIX): tests/meadow_watch_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/meadow_watch_tests.cpp -o $@ -lz
bin/meadow-watch-game-tests$(SUFFIX): tests/meadow_watch_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/meadow_watch_game_tests.cpp -o $@ $(SDLLIBS) -lz

#048 original raw-system catalogue, station plans and read-only native query.
bin/catalog-tests$(SUFFIX): tests/catalog_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/catalog_tests.cpp -o $@ -lz
bin/catalog-game-tests$(SUFFIX): tests/catalog_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/catalog_game_tests.cpp -o $@ $(SDLLIBS) -lz

# Focused source round049: no App/SDL link, no game binary rebuild.
bin/galaxy-tests$(SUFFIX): tests/galaxy_tests.cpp src/galaxy.hpp src/surface_extent.hpp src/star_system.hpp src/catalog_json.hpp src/catalog_risk.hpp src/station_plan.hpp src/world_generation.hpp src/core.hpp src/web_json.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/galaxy_tests.cpp -o $@ -lz
# Focused source round050, no game/App/SDL rebuild.
bin/field-tests$(SUFFIX): tests/field_tests.cpp tests/field_json.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/field_tests.cpp -o $@ -lz
# Source051: focused vestige/core tests only, no game/SDL build.
bin/vestige-tests$(SUFFIX): tests/vestige_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/vestige_tests.cpp -o $@ -lz

# Source052: focused B-03 core, no game/SDL.
bin/beacon-tests$(SUFFIX): tests/beacon_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/beacon_tests.cpp -o $@ -lz

# Source053: local chest/custodian persistence CPU only, no game/SDL.
bin/chest-tests$(SUFFIX): tests/chest_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/chest_tests.cpp -o $@ -lz

# Source054: interior watch mechanics with explicit aim; CPU only.
bin/watch-tests$(SUFFIX): tests/watch_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/watch_tests.cpp -o $@ -lz

# Source055: PC interior sight + watch CPU adapter; no game/SDL.
bin/watch-pc-tests$(SUFFIX): tests/watch_pc_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/watch_pc_tests.cpp -o $@ -lz

# Source056: custodian resolver + passcode lifecycle + CPU combat continuation.
bin/gate-tests$(SUFFIX): tests/gate_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/gate_tests.cpp -o $@ -lz

# Source057: orbital wreck placement/state/radio/boarding/rescue/chest CPU only.
bin/wreck-tests$(SUFFIX): tests/wreck_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/wreck_tests.cpp -o $@ -lz

# Source058: fortress plan/persistence/combat/chest mechanics; CPU only.
bin/fort-tests$(SUFFIX): tests/fort_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/fort_tests.cpp -o $@ -lz

# 059: real App catalogue reference console (not travel); CPU requires no corpus.
bin/catalog-console-tests$(SUFFIX): tests/catalog_console_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/catalog_console_tests.cpp -o $@
bin/catalog-console-game-tests$(SUFFIX): tests/catalog_console_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/catalog_console_game_tests.cpp -o $@ $(SDLLIBS) -lz

# 060: explicit catalogue-origin new game and native25 provenance; no travel.
bin/catalog-origin-tests$(SUFFIX): tests/catalog_origin_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/catalog_origin_tests.cpp -o $@
bin/catalog-origin-game-tests$(SUFFIX): tests/catalog_origin_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/catalog_origin_game_tests.cpp -o $@ $(SDLLIBS) -lz

# 061: selected natural-body new game and catalogue-risk roster integration.
bin/catalog-selection-tests$(SUFFIX): tests/catalog_selection_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/catalog_selection_tests.cpp -o $@
bin/catalog-selection-game-tests$(SUFFIX): tests/catalog_selection_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/catalog_selection_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/iolite-tests$(SUFFIX): tests/iolite_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/iolite_tests.cpp -o $@
bin/iolite-game-tests$(SUFFIX): tests/iolite_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/iolite_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/meadow-surface-tests$(SUFFIX): tests/meadow_surface_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/meadow_surface_tests.cpp -o $@
bin/meadow-surface-game-tests$(SUFFIX): tests/meadow_surface_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/meadow_surface_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/probe-surface-tests$(SUFFIX): tests/probe_surface_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/probe_surface_tests.cpp -o $@
bin/probe-surface-game-tests$(SUFFIX): tests/probe_surface_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/probe_surface_game_tests.cpp -o $@ $(SDLLIBS) -lz

bin/mining65-tests$(SUFFIX): tests/mining65_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/mining65_tests.cpp -o $@
bin/mining65-game-tests$(SUFFIX): tests/mining65_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/mining65_game_tests.cpp -o $@ $(SDLLIBS) -lz

#066 read-only galactic reference, no game binary replacement.
bin/stellar66-tests$(SUFFIX): tests/stellar66_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/stellar66_tests.cpp -o $@ -lz
bin/stellar66-game-tests$(SUFFIX): tests/stellar66_game_tests.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/stellar66_game_tests.cpp -o $@ $(SDLLIBS) -lz

#067 RI-01 mechanics only. No App/runtime/save activation.
bin/reactor67-tests$(SUFFIX): tests/reactor67_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/reactor67_tests.cpp -o $@ -lz

#068 ordinary YardVisit mechanics + actual visit-derived RI-01 purchase, not App/runtime.
bin/yard68-tests$(SUFFIX): tests/yard68_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/yard68_tests.cpp -o $@ -lz

#069 ordinary-yard economics + owned visit services; not App/runtime/save.
bin/supply69-tests$(SUFFIX): tests/supply69_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/supply69_tests.cpp -o $@ -lz

#070 complete mechanical session checkpoints/settlement + original variable-cap ScrewUnit.
bin/session70-tests$(SUFFIX): tests/session70_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/session70_tests.cpp -o $@ -lz

#071 isolated session disk codec/repository; does not read or write native .vyn slots.
bin/archive71-tests$(SUFFIX): tests/archive71_tests.cpp tests/archive71_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/archive71_tests.cpp -o $@ -lz

#072 real App snapshot fixtures + surface/yard single-record resource acceptance bridge.
bin/handoff72-fixture-game$(SUFFIX): tests/handoff72_fixture_game.cpp $(wildcard src/*.hpp) src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/handoff72_fixture_game.cpp -o $@ $(SDLLIBS) -lz
bin/handoff72-tests$(SUFFIX): tests/handoff72_tests.cpp tests/archive71_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/handoff72_tests.cpp -o $@ -lz

#073 physical surface-to-orbit flight and validated native surface owner.
bin/flight73-tests$(SUFFIX): tests/flight73_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/flight73_tests.cpp -o $@ -lz
bin/surface-flight73-tests$(SUFFIX): tests/surface_flight73_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/surface_flight73_tests.cpp -o $@ -lz

#074 real local ordinary-station transit. i686-only round by explicit user exception.
bin/transit74-tests$(SUFFIX): tests/transit74_tests.cpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/transit74_tests.cpp -o $@ -lz

#075 prepared receiver/revisit tests. NOT compiled in round075 (user instruction).
bin/station75-tests$(SUFFIX): tests/station75_tests.cpp tests/station75_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/station75_tests.cpp -o $@ -lz

#076 prepared joint-station archive/IO tests. No builds authorized this round.
bin/station76-tests$(SUFFIX): tests/station76_tests.cpp tests/station75_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/station76_tests.cpp -o $@ -lz

#077 prepared first-arrival publication tests. No build authorization.
bin/station77-tests$(SUFFIX): tests/station77_tests.cpp tests/station75_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/station77_tests.cpp -o $@ -lz

#078 prepared unified-owner archive/transitions tests. No build authorization.
bin/journey78-tests$(SUFFIX): tests/journey78_tests.cpp tests/station75_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/journey78_tests.cpp -o $@ -lz

#079 prepared controller/recovery/normalized-input tests. No build authorization.
bin/journey79-tests$(SUFFIX): tests/journey79_tests.cpp tests/station75_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/journey79_tests.cpp -o $@ -lz

#080 prepared scene/panel/PC interaction tests. No build authorization.
bin/journey80-tests$(SUFFIX): tests/journey80_tests.cpp tests/station75_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/journey80_tests.cpp -o $@ -lz

#081 authorized regression target; validation runner uses private qa binaries.
bin/journey81-tests$(SUFFIX): tests/journey81_tests.cpp tests/station75_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) tests/journey81_tests.cpp -o $@ -lz

#082 opt-in SDL/GL expedition host, separate from default App startup.
bin/journey82-tests$(SUFFIX): tests/journey82_tests.cpp tests/station75_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/journey82_tests.cpp -o $@ $(SDLLIBS) -lz

#083 native-art presentation regression, includes the unchanged082 SDL route.
bin/journey83-tests$(SUFFIX): tests/journey83_tests.cpp tests/journey82_tests.cpp tests/station75_support.hpp $(wildcard src/*.hpp)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(WARN) $(ARCHFLAGS) $(SDLFLAGS) tests/journey83_tests.cpp -o $@ $(SDLLIBS) -lz

# Focused experimental audio84; compilers run serially.
check-journey84:
	python3 -B tools/check-journey84.py native
	python3 -B tools/check-journey84.py i686
	python3 -B tools/check-journey84.py sanitizers
	python3 -B tools/check-journey84.py sanitizers-i686

#085 dedicated expedition slot-manager integration (serial).
check-journey85:
	python3 -B tools/check-journey85.py native
	python3 -B tools/check-journey85.py i686
	python3 -B tools/check-journey85.py sanitizers
	python3 -B tools/check-journey85.py sanitizers-i686

#086 normal-menu lifecycle and native bank selection; serial builders.
check-journey86:
	python3 -B tools/check-journey86.py native
	python3 -B tools/check-journey86.py i686
	python3 -B tools/check-journey86.py sanitizers
	python3 -B tools/check-journey86.py sanitizers-i686

#087 same-owner cargo/resources, real SDLhost harness; no automatic fullApp package.
check-journey87:
	python3 -B tools/check-journey87.py native
	python3 -B tools/check-journey87.py i686
	python3 -B tools/check-journey87.py sanitizers
	python3 -B tools/check-journey87.py sanitizers-i686

#088 risk-scaled station cargo integration; unchanged main regression once native.
.PHONY: check-journey88 check-journey88-i686 check-journey88-sanitizers check-journey88-sanitizers-i686
check-journey88:
	python3 -B tools/check-journey88.py native
check-journey88-i686:
	python3 -B tools/check-journey88.py i686
check-journey88-sanitizers:
	python3 -B tools/check-journey88.py sanitizers
check-journey88-sanitizers-i686:
	python3 -B tools/check-journey88.py sanitizers-i686

#089 currentowner RI-01 install/recharge/reserve, risk-scaled integration.
.PHONY: check-journey89 check-journey89-i686 check-journey89-sanitizers check-journey89-sanitizers-i686
check-journey89:
	python3 -B tools/check-journey89.py native
check-journey89-i686:
	python3 -B tools/check-journey89.py i686
check-journey89-sanitizers:
	python3 -B tools/check-journey89.py sanitizers
check-journey89-sanitizers-i686:
	python3 -B tools/check-journey89.py sanitizers-i686

#090 origin return, current resources, Journey2; focused risk-scaled matrix.
.PHONY: check-journey90 check-journey90-i686 check-journey90-sanitizers check-journey90-sanitizers-i686
check-journey90:
	python3 -B tools/check-journey90.py native
check-journey90-i686:
	python3 -B tools/check-journey90.py i686
check-journey90-sanitizers:
	python3 -B tools/check-journey90.py sanitizers
check-journey90-sanitizers-i686:
	python3 -B tools/check-journey90.py sanitizers-i686 --timeout 1800

#091 Focused autosave checks; no game build or historical suite.
.PHONY: check-journey91 check-journey91-i686 check-journey91-sanitizers check-journey91-policy-i686
check-journey91:
	python3 -B tools/check-journey91.py native
check-journey91-i686:
	python3 -B tools/check-journey91.py i686
check-journey91-sanitizers:
	python3 -B tools/check-journey91.py sanitizers
# Scheduler ONLY; full IO32san attempt exceeded240s, see status receipt.
check-journey91-policy-i686:
	python3 -B tools/check-journey91.py policy-i686

#092 Copy publication and actual manager consumers, not a full game build.
.PHONY: check-journey92 check-journey92-i686 check-journey92-sanitizers check-journey92-io-i686
check-journey92:
	python3 -B tools/check-journey92.py native
check-journey92-i686:
	python3 -B tools/check-journey92.py i686
check-journey92-sanitizers:
	python3 -B tools/check-journey92.py sanitizers
# NEW bytes-only publication/fault/race boundary under32-bit sanitizers.
check-journey92-io-i686:
	python3 -B tools/check-journey92.py io-i686

#093 Focused returned-cabin owner/SDL checks. Run modes sequentially on low RAM.
.PHONY: check-journey93 check-journey93-i686 check-journey93-sanitizers check-journey93-sanitizers-i686
check-journey93:
	python3 -B tools/check-journey93.py native
check-journey93-i686:
	python3 -B tools/check-journey93.py i686
check-journey93-sanitizers:
	python3 -B tools/check-journey93.py sanitizers
# Single decode + owner guards/conservation, not large joint IO32san.
check-journey93-sanitizers-i686:
	python3 -B tools/check-journey93.py sanitizers-i686

#094 Repeat local cycle, currentowner+Journey3+UI. Run modes sequentially on low RAM.
.PHONY: check-journey94 check-journey94-i686 check-journey94-sanitizers check-journey94-sanitizers-i686
check-journey94:
	python3 -B tools/check-journey94.py native
check-journey94-i686:
	python3 -B tools/check-journey94.py i686
check-journey94-sanitizers:
	python3 -B tools/check-journey94.py sanitizers
check-journey94-sanitizers-i686:
	python3 -B tools/check-journey94.py sanitizers-i686

#095 Original articulated flight/dock art; focused modes, no full-game build.
.PHONY: check-flight95 check-flight95-i686 check-flight95-sanitizers
check-flight95:
	python3 -B tools/check-flight95.py native
check-flight95-i686:
	python3 -B tools/check-flight95.py i686
check-flight95-sanitizers:
	python3 -B tools/check-flight95.py sanitizers

#096 Current returned-cabin RI01 resource transaction; serial focused modes.
.PHONY: check-return96 check-return96-i686 check-return96-sanitizers
check-return96:
	python3 -B tools/check-return96.py native
check-return96-i686:
	python3 -B tools/check-return96.py i686
check-return96-sanitizers:
	python3 -B tools/check-return96.py sanitizers

#097 Actual App borrowed surface runtime; native includes frozen pre097 comparison.
.PHONY: check-surface97 check-surface97-i686 check-surface97-sanitizers
check-surface97:
	python3 -B tools/check-surface97.py native
check-surface97-i686:
	python3 -B tools/check-surface97.py i686
check-surface97-sanitizers:
	python3 -B tools/check-surface97.py sanitizers

.PHONY: check-suit98 check-suit98-i686 check-suit98-sanitizers
check-suit98:
	python3 -B tools/check-suit98.py native
check-suit98-i686:
	python3 -B tools/check-suit98.py i686
check-suit98-sanitizers:
	python3 -B tools/check-suit98.py sanitizers

.PHONY: check-restore99 check-restore99-i686 check-restore99-sanitizers
check-restore99:
	python3 -B tools/check-restore99.py native
check-restore99-i686:
	python3 -B tools/check-restore99.py i686
check-restore99-sanitizers:
	python3 -B tools/check-restore99.py sanitizers

.PHONY: check-materialize100 check-materialize100-i686 check-materialize100-sanitizers
check-materialize100:
	python3 -B tools/check-materialize100.py native
check-materialize100-i686:
	python3 -B tools/check-materialize100.py i686
check-materialize100-sanitizers:
	python3 -B tools/check-materialize100.py sanitizers

.PHONY: check-encounter101 check-encounter101-i686 check-encounter101-sanitizers
check-encounter101:
	python3 -B tools/check-encounter101.py native
check-encounter101-i686:
	python3 -B tools/check-encounter101.py i686
check-encounter101-sanitizers:
	python3 -B tools/check-encounter101.py sanitizers

.PHONY: check-surface-state102 check-surface-state102-i686 check-surface-state102-sanitizers
check-surface-state102:
	python3 -B tools/check-surface-state102.py native
check-surface-state102-i686:
	python3 -B tools/check-surface-state102.py i686
check-surface-state102-sanitizers:
	python3 -B tools/check-surface-state102.py sanitizers

.PHONY: check-return-surface103 check-return-surface103-i686 check-return-surface103-sanitizers
check-return-surface103:
	python3 -B tools/check-return-surface103.py native
check-return-surface103-i686:
	python3 -B tools/check-return-surface103.py i686
check-return-surface103-sanitizers:
	python3 -B tools/check-return-surface103.py sanitizers

.PHONY: check-return-resources104 check-return-resources104-i686 check-return-resources104-sanitizers
check-return-resources104:
	python3 -B tools/check-return-resources104.py native
check-return-resources104-i686:
	python3 -B tools/check-return-resources104.py i686
check-return-resources104-sanitizers:
	python3 -B tools/check-return-resources104.py sanitizers

.PHONY: check-surface-tick105 check-surface-tick105-i686 check-surface-tick105-sanitizers
check-surface-tick105:
	python3 -B tools/check-surface-tick105.py native
check-surface-tick105-i686:
	python3 -B tools/check-surface-tick105.py i686
check-surface-tick105-sanitizers:
	python3 -B tools/check-surface-tick105.py sanitizers

.PHONY: check-return-service106 check-return-service106-i686 check-return-service106-sanitizers
check-return-service106:
	python3 -B tools/check-return-service106.py native
check-return-service106-i686:
	python3 -B tools/check-return-service106.py i686
check-return-service106-sanitizers:
	python3 -B tools/check-return-service106.py sanitizers

.PHONY: check-reference107 check-reference107-i686 check-reference107-sanitizers
check-reference107:
	python3 -B tools/check-reference107.py native
check-reference107-i686:
	python3 -B tools/check-reference107.py i686
check-reference107-sanitizers:
	python3 -B tools/check-reference107.py sanitizers

.PHONY: check-hardware108-extracted check-hardware108-scripts
check-hardware108-extracted:
	python3 -B tools/check-hardware108-extracted.py
check-hardware108-scripts:
	python3 -B tests/hardware108_script_tests.py
