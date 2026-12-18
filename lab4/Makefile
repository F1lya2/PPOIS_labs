CMAKE ?= cmake
CTEST ?= ctest
GCOV ?= gcov
LCOV ?= lcov
COVERAGE_MIN ?= 90
CPPCHECK ?= cppcheck
DOXYGEN ?= doxygen

.PHONY: all test coverage lint docs sanitize package clean

all:
	$(CMAKE) -S . -B build -DCMAKE_BUILD_TYPE=Release
	$(CMAKE) --build build --parallel

test: all
	$(CTEST) --test-dir build --output-on-failure --no-tests=error

# Merge the zero-count baseline so unexecuted sources count toward the threshold.
define report_coverage
	$(LCOV) --capture --directory build-coverage --gcov-tool "$(GCOV)" --output-file coverage/run.info
	$(LCOV) --add-tracefile coverage/baseline.info --add-tracefile coverage/run.info --output-file coverage/merged.info
	$(LCOV) --extract coverage/merged.info "$(CURDIR)/src/*" "$(CURDIR)/include/*" "$(CURDIR)/main.cpp" --output-file coverage/$(1).info
	$(LCOV) --summary coverage/$(1).info
	awk -F: -v minimum="$(COVERAGE_MIN)" '/^LF:/ { total += $$2 } /^LH:/ { hit += $$2 } END { if (!total || hit * 100 <= minimum * total) { printf "Line coverage must exceed %s%% (%d/%d lines covered)\n", minimum, hit, total; exit 1 } printf "Line coverage passed: %.2f%% (must exceed %s%%)\n", hit * 100 / total, minimum }' coverage/$(1).info
endef

coverage:
	$(CMAKE) -S . -B build-coverage -DLAB4_COVERAGE=ON -DCMAKE_BUILD_TYPE=Debug
	$(CMAKE) --build build-coverage --parallel
	find build-coverage -name '*.gcda' -delete
	mkdir -p coverage
	$(LCOV) --capture --initial --directory build-coverage --gcov-tool "$(GCOV)" --output-file coverage/baseline.info
	$(CTEST) --test-dir build-coverage --output-on-failure --no-tests=error -R '^unit\.'
	$(call report_coverage,unit-coverage)
	$(CTEST) --test-dir build-coverage --output-on-failure --no-tests=error -R '^integration\.'
	$(call report_coverage,coverage)

lint:
	$(CPPCHECK) --enable=warning,performance --std=c++17 --error-exitcode=1 -I include main.cpp src tests

docs:
	mkdir -p build
	$(DOXYGEN) Doxyfile

sanitize:
	$(CMAKE) -S . -B build-sanitize -DLAB4_SANITIZE=ON -DCMAKE_BUILD_TYPE=Debug
	$(CMAKE) --build build-sanitize --parallel
	$(CTEST) --test-dir build-sanitize --output-on-failure --no-tests=error

package: all
	tar -czf build/lab4-linux-x86_64.tar.gz -C build lab4 -C .. README.md

clean:
	$(CMAKE) -E rm -rf build build-coverage build-sanitize coverage
