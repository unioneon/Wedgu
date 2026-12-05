# Driver regression tests imported with upstream 73c0b83.
include Makefile
upstream-driver-tests: build/upstream-tests/kysona_hide_test.exe.passed build/upstream-tests/airpods_protocol_test.exe.passed build/upstream-tests/aula_mouse_driver_test.exe.passed build/upstream-tests/darkrim_driver_test.exe.passed build/upstream-tests/rog_omni_driver_test.exe.passed build/upstream-tests/nuphy_driver_test.exe.passed build/upstream-tests/nuphy_protocol_test.exe.passed build/upstream-tests/maono_driver_test.exe.passed build/upstream-tests/astro_driver_test.exe.passed build/upstream-tests/corsair_bragi_driver_test.exe.passed build/upstream-tests/steelseries_mouse_test.exe.passed build/upstream-tests/pulsar_feinmann_test.exe.passed build/upstream-tests/razer_barracuda_chroma_test.exe.passed build/upstream-tests/rapoo_protocol_test.exe.passed build/upstream-tests/sony_inzone_protocol_test.exe.passed build/upstream-tests/rapoo_driver_test.exe.passed build/upstream-tests/rawm_protocol_test.exe.passed build/upstream-tests/rawm_driver_test.exe.passed build/upstream-tests/ninjutso_driver_test.exe.passed build/upstream-tests/cherry_driver_test.exe.passed build/upstream-tests/cherry_xtrfy_driver_test.exe.passed build/upstream-tests/machenike_driver_test.exe.passed build/upstream-tests/niceboy_driver_test.exe.passed build/upstream-tests/redragon_evision_driver_test.exe.passed build/upstream-tests/alienware_driver_test.exe.passed build/upstream-tests/audeze_driver_test.exe.passed build/upstream-tests/roccat_driver_test.exe.passed build/upstream-tests/mchose_modern_driver_test.exe.passed build/upstream-tests/mchose_v9pro_driver_test.exe.passed build/upstream-tests/mchose_v9turbo_driver_test.exe.passed build/upstream-tests/xiberia_driver_test.exe.passed build/upstream-tests/mchose_driver_test.exe.passed build/upstream-tests/vgn_driver_test.exe.passed build/upstream-tests/beiying_driver_test.exe.passed build/upstream-tests/vaxee_driver_test.exe.passed build/upstream-tests/finalmouse_driver_test.exe.passed build/upstream-tests/keychron_driver_test.exe.passed build/upstream-tests/hyperx_haste_driver_test.exe.passed build/upstream-tests/hyperx_dart_driver_test.exe.passed build/upstream-tests/jbl_speaker_protocol_test.exe.passed build/upstream-tests/jbl_quantum810_driver_test.exe.passed build/upstream-tests/hyperx_cloud_flight_s_driver_test.exe.passed build/upstream-tests/aula_sc580_test.exe.passed build/upstream-tests/hyperx_stinger_driver_test.exe.passed build/upstream-tests/rongyuan_driver_test.exe.passed build/upstream-tests/galaxy_buds_protocol_test.exe.passed build/upstream-tests/sony_headphones_protocol_test.exe.passed build/upstream-tests/soundcore_protocol_test.exe.passed build/upstream-tests/logitech_g735_driver_test.exe.passed build/upstream-tests/xenta_protocol_test.exe.passed build/upstream-tests/incott_protocol_test.exe.passed build/upstream-tests/incott_driver_test.exe.passed build/upstream-tests/jabra_driver_test.exe.passed build/upstream-tests/pulsar_driver_test.exe.passed build/upstream-tests/gamesir_ble_protocol_test.exe.passed

build/upstream-tests/kysona_hide_test.exe.passed: tests/kysona_hide_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall tests/kysona_hide_test.cpp -o build/upstream-tests/kysona_hide_test.exe
	./build/upstream-tests/kysona_hide_test.exe
	@touch build/upstream-tests/kysona_hide_test.exe.passed

build/upstream-tests/airpods_protocol_test.exe.passed: tests/airpods_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall -Isrc tests/airpods_protocol_test.cpp -o build/upstream-tests/airpods_protocol_test.exe
	./build/upstream-tests/airpods_protocol_test.exe
	@touch build/upstream-tests/airpods_protocol_test.exe.passed

build/upstream-tests/aula_mouse_driver_test.exe.passed: tests/aula_mouse_driver_test.cpp src/drivers/aula_mouse.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/aula_mouse_driver_test.cpp src/drivers/aula_mouse.cpp -o build/upstream-tests/aula_mouse_driver_test.exe
	./build/upstream-tests/aula_mouse_driver_test.exe
	@touch build/upstream-tests/aula_mouse_driver_test.exe.passed

build/upstream-tests/darkrim_driver_test.exe.passed: tests/darkrim_driver_test.cpp src/drivers/darkrim.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/darkrim_driver_test.cpp src/drivers/darkrim.cpp -o build/upstream-tests/darkrim_driver_test.exe
	./build/upstream-tests/darkrim_driver_test.exe
	@touch build/upstream-tests/darkrim_driver_test.exe.passed

build/upstream-tests/rog_omni_driver_test.exe.passed: tests/rog_omni_driver_test.cpp src/drivers/rog.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/rog_omni_driver_test.cpp src/drivers/rog.cpp -o build/upstream-tests/rog_omni_driver_test.exe
	./build/upstream-tests/rog_omni_driver_test.exe
	@touch build/upstream-tests/rog_omni_driver_test.exe.passed

build/upstream-tests/nuphy_driver_test.exe.passed: tests/nuphy_driver_test.cpp src/drivers/nuphy.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/nuphy_driver_test.cpp src/drivers/nuphy.cpp -o build/upstream-tests/nuphy_driver_test.exe
	./build/upstream-tests/nuphy_driver_test.exe
	@touch build/upstream-tests/nuphy_driver_test.exe.passed

build/upstream-tests/nuphy_protocol_test.exe.passed: tests/nuphy_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/nuphy_protocol_test.cpp -o build/upstream-tests/nuphy_protocol_test.exe
	./build/upstream-tests/nuphy_protocol_test.exe
	@touch build/upstream-tests/nuphy_protocol_test.exe.passed

build/upstream-tests/maono_driver_test.exe.passed: tests/maono_driver_test.cpp src/drivers/maono.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/maono_driver_test.cpp src/drivers/maono.cpp -o build/upstream-tests/maono_driver_test.exe
	./build/upstream-tests/maono_driver_test.exe
	@touch build/upstream-tests/maono_driver_test.exe.passed

build/upstream-tests/astro_driver_test.exe.passed: tests/astro_driver_test.cpp src/drivers/astro.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/astro_driver_test.cpp src/drivers/astro.cpp -o build/upstream-tests/astro_driver_test.exe
	./build/upstream-tests/astro_driver_test.exe
	@touch build/upstream-tests/astro_driver_test.exe.passed

build/upstream-tests/corsair_bragi_driver_test.exe.passed: tests/corsair_bragi_driver_test.cpp src/drivers/corsair.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/corsair_bragi_driver_test.cpp src/drivers/corsair.cpp -o build/upstream-tests/corsair_bragi_driver_test.exe
	./build/upstream-tests/corsair_bragi_driver_test.exe
	@touch build/upstream-tests/corsair_bragi_driver_test.exe.passed

build/upstream-tests/steelseries_mouse_test.exe.passed: tests/steelseries_mouse_test.cpp src/drivers/steelseries.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/steelseries_mouse_test.cpp src/drivers/steelseries.cpp -o build/upstream-tests/steelseries_mouse_test.exe
	./build/upstream-tests/steelseries_mouse_test.exe
	@touch build/upstream-tests/steelseries_mouse_test.exe.passed

build/upstream-tests/pulsar_feinmann_test.exe.passed: tests/pulsar_feinmann_test.cpp src/drivers/pulsar.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/pulsar_feinmann_test.cpp src/drivers/pulsar.cpp -o build/upstream-tests/pulsar_feinmann_test.exe
	./build/upstream-tests/pulsar_feinmann_test.exe
	@touch build/upstream-tests/pulsar_feinmann_test.exe.passed

build/upstream-tests/razer_barracuda_chroma_test.exe.passed: tests/razer_barracuda_chroma_test.cpp src/drivers/razer_headset.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/razer_barracuda_chroma_test.cpp src/drivers/razer_headset.cpp -o build/upstream-tests/razer_barracuda_chroma_test.exe
	./build/upstream-tests/razer_barracuda_chroma_test.exe
	@touch build/upstream-tests/razer_barracuda_chroma_test.exe.passed

build/upstream-tests/rapoo_protocol_test.exe.passed: tests/rapoo_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall tests/rapoo_protocol_test.cpp -o build/upstream-tests/rapoo_protocol_test.exe
	./build/upstream-tests/rapoo_protocol_test.exe
	@touch build/upstream-tests/rapoo_protocol_test.exe.passed

build/upstream-tests/sony_inzone_protocol_test.exe.passed: tests/sony_inzone_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall tests/sony_inzone_protocol_test.cpp -o build/upstream-tests/sony_inzone_protocol_test.exe
	./build/upstream-tests/sony_inzone_protocol_test.exe
	@touch build/upstream-tests/sony_inzone_protocol_test.exe.passed

build/upstream-tests/rapoo_driver_test.exe.passed: tests/rapoo_driver_test.cpp src/drivers/rapoo.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/rapoo_driver_test.cpp src/drivers/rapoo.cpp -o build/upstream-tests/rapoo_driver_test.exe
	./build/upstream-tests/rapoo_driver_test.exe
	@touch build/upstream-tests/rapoo_driver_test.exe.passed

build/upstream-tests/rawm_protocol_test.exe.passed: tests/rawm_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall tests/rawm_protocol_test.cpp -o build/upstream-tests/rawm_protocol_test.exe
	./build/upstream-tests/rawm_protocol_test.exe
	@touch build/upstream-tests/rawm_protocol_test.exe.passed

build/upstream-tests/rawm_driver_test.exe.passed: tests/rawm_driver_test.cpp src/drivers/rawm.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/rawm_driver_test.cpp src/drivers/rawm.cpp -o build/upstream-tests/rawm_driver_test.exe
	./build/upstream-tests/rawm_driver_test.exe
	@touch build/upstream-tests/rawm_driver_test.exe.passed

build/upstream-tests/ninjutso_driver_test.exe.passed: tests/ninjutso_driver_test.cpp src/drivers/ninjutso.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/ninjutso_driver_test.cpp src/drivers/ninjutso.cpp -o build/upstream-tests/ninjutso_driver_test.exe
	./build/upstream-tests/ninjutso_driver_test.exe
	@touch build/upstream-tests/ninjutso_driver_test.exe.passed

build/upstream-tests/cherry_driver_test.exe.passed: tests/cherry_driver_test.cpp src/drivers/cherry.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/cherry_driver_test.cpp src/drivers/cherry.cpp -o build/upstream-tests/cherry_driver_test.exe
	./build/upstream-tests/cherry_driver_test.exe
	@touch build/upstream-tests/cherry_driver_test.exe.passed

build/upstream-tests/cherry_xtrfy_driver_test.exe.passed: tests/cherry_xtrfy_driver_test.cpp src/drivers/cherry.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/cherry_xtrfy_driver_test.cpp src/drivers/cherry.cpp -o build/upstream-tests/cherry_xtrfy_driver_test.exe
	./build/upstream-tests/cherry_xtrfy_driver_test.exe
	@touch build/upstream-tests/cherry_xtrfy_driver_test.exe.passed

build/upstream-tests/machenike_driver_test.exe.passed: tests/machenike_driver_test.cpp src/drivers/machenike.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/machenike_driver_test.cpp src/drivers/machenike.cpp -o build/upstream-tests/machenike_driver_test.exe
	./build/upstream-tests/machenike_driver_test.exe
	@touch build/upstream-tests/machenike_driver_test.exe.passed

build/upstream-tests/niceboy_driver_test.exe.passed: tests/niceboy_driver_test.cpp src/drivers/niceboy.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/niceboy_driver_test.cpp src/drivers/niceboy.cpp -o build/upstream-tests/niceboy_driver_test.exe
	./build/upstream-tests/niceboy_driver_test.exe
	@touch build/upstream-tests/niceboy_driver_test.exe.passed

build/upstream-tests/redragon_evision_driver_test.exe.passed: tests/redragon_evision_driver_test.cpp src/drivers/redragon_evision.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/redragon_evision_driver_test.cpp src/drivers/redragon_evision.cpp -o build/upstream-tests/redragon_evision_driver_test.exe
	./build/upstream-tests/redragon_evision_driver_test.exe
	@touch build/upstream-tests/redragon_evision_driver_test.exe.passed

build/upstream-tests/alienware_driver_test.exe.passed: tests/alienware_driver_test.cpp src/drivers/alienware.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/alienware_driver_test.cpp src/drivers/alienware.cpp -o build/upstream-tests/alienware_driver_test.exe
	./build/upstream-tests/alienware_driver_test.exe
	@touch build/upstream-tests/alienware_driver_test.exe.passed

build/upstream-tests/audeze_driver_test.exe.passed: tests/audeze_driver_test.cpp src/drivers/audeze.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/audeze_driver_test.cpp src/drivers/audeze.cpp -o build/upstream-tests/audeze_driver_test.exe
	./build/upstream-tests/audeze_driver_test.exe
	@touch build/upstream-tests/audeze_driver_test.exe.passed

build/upstream-tests/roccat_driver_test.exe.passed: tests/roccat_driver_test.cpp src/drivers/roccat.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/roccat_driver_test.cpp src/drivers/roccat.cpp -o build/upstream-tests/roccat_driver_test.exe
	./build/upstream-tests/roccat_driver_test.exe
	@touch build/upstream-tests/roccat_driver_test.exe.passed

build/upstream-tests/mchose_modern_driver_test.exe.passed: tests/mchose_modern_driver_test.cpp src/drivers/mchose_modern.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/mchose_modern_driver_test.cpp src/drivers/mchose_modern.cpp -o build/upstream-tests/mchose_modern_driver_test.exe
	./build/upstream-tests/mchose_modern_driver_test.exe
	@touch build/upstream-tests/mchose_modern_driver_test.exe.passed

build/upstream-tests/mchose_v9pro_driver_test.exe.passed: tests/mchose_v9pro_driver_test.cpp src/drivers/mchose_v9pro.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/mchose_v9pro_driver_test.cpp src/drivers/mchose_v9pro.cpp -o build/upstream-tests/mchose_v9pro_driver_test.exe
	./build/upstream-tests/mchose_v9pro_driver_test.exe
	@touch build/upstream-tests/mchose_v9pro_driver_test.exe.passed

build/upstream-tests/mchose_v9turbo_driver_test.exe.passed: tests/mchose_v9turbo_driver_test.cpp src/drivers/mchose_v9turbo.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/mchose_v9turbo_driver_test.cpp src/drivers/mchose_v9turbo.cpp -o build/upstream-tests/mchose_v9turbo_driver_test.exe
	./build/upstream-tests/mchose_v9turbo_driver_test.exe
	@touch build/upstream-tests/mchose_v9turbo_driver_test.exe.passed

build/upstream-tests/xiberia_driver_test.exe.passed: tests/xiberia_driver_test.cpp src/drivers/xiberia.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/xiberia_driver_test.cpp src/drivers/xiberia.cpp -o build/upstream-tests/xiberia_driver_test.exe
	./build/upstream-tests/xiberia_driver_test.exe
	@touch build/upstream-tests/xiberia_driver_test.exe.passed

build/upstream-tests/mchose_driver_test.exe.passed: tests/mchose_driver_test.cpp src/drivers/mchose.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/mchose_driver_test.cpp src/drivers/mchose.cpp -o build/upstream-tests/mchose_driver_test.exe
	./build/upstream-tests/mchose_driver_test.exe
	@touch build/upstream-tests/mchose_driver_test.exe.passed

build/upstream-tests/vgn_driver_test.exe.passed: tests/vgn_driver_test.cpp src/drivers/vgn.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/vgn_driver_test.cpp src/drivers/vgn.cpp -o build/upstream-tests/vgn_driver_test.exe
	./build/upstream-tests/vgn_driver_test.exe
	@touch build/upstream-tests/vgn_driver_test.exe.passed

build/upstream-tests/beiying_driver_test.exe.passed: tests/beiying_driver_test.cpp src/drivers/eweadn.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/beiying_driver_test.cpp src/drivers/eweadn.cpp -o build/upstream-tests/beiying_driver_test.exe
	./build/upstream-tests/beiying_driver_test.exe
	@touch build/upstream-tests/beiying_driver_test.exe.passed

build/upstream-tests/vaxee_driver_test.exe.passed: tests/vaxee_driver_test.cpp src/drivers/vaxee.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/vaxee_driver_test.cpp src/drivers/vaxee.cpp -o build/upstream-tests/vaxee_driver_test.exe
	./build/upstream-tests/vaxee_driver_test.exe
	@touch build/upstream-tests/vaxee_driver_test.exe.passed

build/upstream-tests/finalmouse_driver_test.exe.passed: tests/finalmouse_driver_test.cpp src/drivers/finalmouse.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/finalmouse_driver_test.cpp src/drivers/finalmouse.cpp -o build/upstream-tests/finalmouse_driver_test.exe
	./build/upstream-tests/finalmouse_driver_test.exe
	@touch build/upstream-tests/finalmouse_driver_test.exe.passed

build/upstream-tests/keychron_driver_test.exe.passed: tests/keychron_driver_test.cpp src/drivers/keychron.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/keychron_driver_test.cpp src/drivers/keychron.cpp -o build/upstream-tests/keychron_driver_test.exe
	./build/upstream-tests/keychron_driver_test.exe
	@touch build/upstream-tests/keychron_driver_test.exe.passed

build/upstream-tests/hyperx_haste_driver_test.exe.passed: tests/hyperx_haste_driver_test.cpp src/drivers/hyperx.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/hyperx_haste_driver_test.cpp src/drivers/hyperx.cpp -o build/upstream-tests/hyperx_haste_driver_test.exe
	./build/upstream-tests/hyperx_haste_driver_test.exe
	@touch build/upstream-tests/hyperx_haste_driver_test.exe.passed

build/upstream-tests/hyperx_dart_driver_test.exe.passed: tests/hyperx_dart_driver_test.cpp src/drivers/hyperx.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/hyperx_dart_driver_test.cpp src/drivers/hyperx.cpp -o build/upstream-tests/hyperx_dart_driver_test.exe
	./build/upstream-tests/hyperx_dart_driver_test.exe
	@touch build/upstream-tests/hyperx_dart_driver_test.exe.passed

build/upstream-tests/jbl_speaker_protocol_test.exe.passed: tests/jbl_speaker_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall -Isrc tests/jbl_speaker_protocol_test.cpp -o build/upstream-tests/jbl_speaker_protocol_test.exe
	./build/upstream-tests/jbl_speaker_protocol_test.exe
	@touch build/upstream-tests/jbl_speaker_protocol_test.exe.passed

build/upstream-tests/jbl_quantum810_driver_test.exe.passed: tests/jbl_quantum810_driver_test.cpp src/drivers/jbl.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/jbl_quantum810_driver_test.cpp src/drivers/jbl.cpp -o build/upstream-tests/jbl_quantum810_driver_test.exe
	./build/upstream-tests/jbl_quantum810_driver_test.exe
	@touch build/upstream-tests/jbl_quantum810_driver_test.exe.passed

build/upstream-tests/hyperx_cloud_flight_s_driver_test.exe.passed: tests/hyperx_cloud_flight_s_driver_test.cpp src/drivers/hyperx.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/hyperx_cloud_flight_s_driver_test.cpp src/drivers/hyperx.cpp -o build/upstream-tests/hyperx_cloud_flight_s_driver_test.exe
	./build/upstream-tests/hyperx_cloud_flight_s_driver_test.exe
	@touch build/upstream-tests/hyperx_cloud_flight_s_driver_test.exe.passed

build/upstream-tests/aula_sc580_test.exe.passed: tests/aula_sc580_test.cpp src/drivers/aula.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/aula_sc580_test.cpp src/drivers/aula.cpp -o build/upstream-tests/aula_sc580_test.exe
	./build/upstream-tests/aula_sc580_test.exe
	@touch build/upstream-tests/aula_sc580_test.exe.passed

build/upstream-tests/hyperx_stinger_driver_test.exe.passed: tests/hyperx_stinger_driver_test.cpp src/drivers/hyperx.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/hyperx_stinger_driver_test.cpp src/drivers/hyperx.cpp -o build/upstream-tests/hyperx_stinger_driver_test.exe
	./build/upstream-tests/hyperx_stinger_driver_test.exe
	@touch build/upstream-tests/hyperx_stinger_driver_test.exe.passed

build/upstream-tests/rongyuan_driver_test.exe.passed: tests/rongyuan_driver_test.cpp src/drivers/rongyuan.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/rongyuan_driver_test.cpp src/drivers/rongyuan.cpp -o build/upstream-tests/rongyuan_driver_test.exe
	./build/upstream-tests/rongyuan_driver_test.exe
	@touch build/upstream-tests/rongyuan_driver_test.exe.passed

build/upstream-tests/galaxy_buds_protocol_test.exe.passed: tests/galaxy_buds_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall tests/galaxy_buds_protocol_test.cpp -o build/upstream-tests/galaxy_buds_protocol_test.exe
	./build/upstream-tests/galaxy_buds_protocol_test.exe
	@touch build/upstream-tests/galaxy_buds_protocol_test.exe.passed

build/upstream-tests/sony_headphones_protocol_test.exe.passed: tests/sony_headphones_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall tests/sony_headphones_protocol_test.cpp -o build/upstream-tests/sony_headphones_protocol_test.exe
	./build/upstream-tests/sony_headphones_protocol_test.exe
	@touch build/upstream-tests/sony_headphones_protocol_test.exe.passed

build/upstream-tests/soundcore_protocol_test.exe.passed: tests/soundcore_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall tests/soundcore_protocol_test.cpp -o build/upstream-tests/soundcore_protocol_test.exe
	./build/upstream-tests/soundcore_protocol_test.exe
	@touch build/upstream-tests/soundcore_protocol_test.exe.passed

build/upstream-tests/logitech_g735_driver_test.exe.passed: tests/logitech_g735_driver_test.cpp src/drivers/logitech_g735.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/logitech_g735_driver_test.cpp src/drivers/logitech_g735.cpp -o build/upstream-tests/logitech_g735_driver_test.exe
	./build/upstream-tests/logitech_g735_driver_test.exe
	@touch build/upstream-tests/logitech_g735_driver_test.exe.passed

build/upstream-tests/xenta_protocol_test.exe.passed: tests/xenta_protocol_test.cpp src/drivers/xenta_protocol.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall -Isrc tests/xenta_protocol_test.cpp src/drivers/xenta_protocol.cpp -o build/upstream-tests/xenta_protocol_test.exe
	./build/upstream-tests/xenta_protocol_test.exe
	@touch build/upstream-tests/xenta_protocol_test.exe.passed

build/upstream-tests/incott_protocol_test.exe.passed: tests/incott_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall -Wextra tests/incott_protocol_test.cpp -o build/upstream-tests/incott_protocol_test.exe
	./build/upstream-tests/incott_protocol_test.exe
	@touch build/upstream-tests/incott_protocol_test.exe.passed

build/upstream-tests/incott_driver_test.exe.passed: tests/incott_driver_test.cpp src/drivers/misc_mice.cpp src/drivers/xenta_protocol.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) -Isrc tests/incott_driver_test.cpp src/drivers/misc_mice.cpp src/drivers/xenta_protocol.cpp -o build/upstream-tests/incott_driver_test.exe
	./build/upstream-tests/incott_driver_test.exe
	@touch build/upstream-tests/incott_driver_test.exe.passed

build/upstream-tests/jabra_driver_test.exe.passed: tests/jabra_driver_test.cpp src/drivers/jabra.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/jabra_driver_test.cpp src/drivers/jabra.cpp -o build/upstream-tests/jabra_driver_test.exe
	./build/upstream-tests/jabra_driver_test.exe
	@touch build/upstream-tests/jabra_driver_test.exe.passed

build/upstream-tests/pulsar_driver_test.exe.passed: tests/pulsar_driver_test.cpp src/drivers/pulsar.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/pulsar_driver_test.cpp src/drivers/pulsar.cpp -o build/upstream-tests/pulsar_driver_test.exe
	./build/upstream-tests/pulsar_driver_test.exe
	@touch build/upstream-tests/pulsar_driver_test.exe.passed

build/upstream-tests/gamesir_ble_protocol_test.exe.passed: tests/gamesir_ble_protocol_test.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) -std=c++17 -O2 -Wall tests/gamesir_ble_protocol_test.cpp -o build/upstream-tests/gamesir_ble_protocol_test.exe
	./build/upstream-tests/gamesir_ble_protocol_test.exe
	@touch build/upstream-tests/gamesir_ble_protocol_test.exe.passed

upstream-driver-tests: build/upstream-tests/atk_zero_driver_test.exe.passed
build/upstream-tests/atk_zero_driver_test.exe.passed: tests/atk_zero_driver_test.cpp src/drivers/atk_bitmouse.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/atk_zero_driver_test.cpp src/drivers/atk_bitmouse.cpp -o build/upstream-tests/atk_zero_driver_test.exe
	./build/upstream-tests/atk_zero_driver_test.exe
	@touch build/upstream-tests/atk_zero_driver_test.exe.passed

upstream-driver-tests: build/upstream-tests/atk_keyboard_driver_test.exe.passed
build/upstream-tests/atk_keyboard_driver_test.exe.passed: tests/atk_keyboard_driver_test.cpp src/drivers/atk_keyboard.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/atk_keyboard_driver_test.cpp src/drivers/atk_keyboard.cpp -o build/upstream-tests/atk_keyboard_driver_test.exe
	./build/upstream-tests/atk_keyboard_driver_test.exe
	@touch build/upstream-tests/atk_keyboard_driver_test.exe.passed

upstream-driver-tests: build/upstream-tests/sonix_driver_test.exe.passed
build/upstream-tests/sonix_driver_test.exe.passed: tests/sonix_driver_test.cpp src/drivers/sonix.cpp $(wildcard src/*.h src/drivers/*.h)
	@mkdir -p build/upstream-tests
	$(CXX) $(CXXFLAGS) tests/sonix_driver_test.cpp src/drivers/sonix.cpp -o build/upstream-tests/sonix_driver_test.exe
	./build/upstream-tests/sonix_driver_test.exe
	@touch build/upstream-tests/sonix_driver_test.exe.passed
