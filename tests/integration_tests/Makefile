# Master Makefile for Makerspace Integration Tests
# Builds and runs all integration test suites

# List of test directories
TEST_DIRS = pf1_authentication \
            pf2_credential_security \
            pf3_user_types_permissions \
            pf4_certifications \
            pf7_invalid_credentials \
            pf8_data_access_control \
            pf9_to_pf12_record_structure \
            pf13_pf14_admin_search \
            nfr02_data_inaccessibility

.PHONY: all clean run test $(TEST_DIRS) \
        run-pf1 run-pf2 run-pf3 run-pf4 run-pf7 run-pf8 run-pf9-12 run-pf13-14 run-nfr02 run-manual

# Build all tests
all: $(TEST_DIRS)

$(TEST_DIRS):
	@echo "========================================"
	@echo "Building $@"
	@echo "========================================"
	$(MAKE) -C $@

# Run all tests (Windows compatible)
run:
	@echo "========================================"
	@echo "Running All Integration Tests"
	@echo "========================================"
	$(MAKE) -C pf1_authentication run
	$(MAKE) -C pf2_credential_security run
	$(MAKE) -C pf3_user_types_permissions run
	$(MAKE) -C pf4_certifications run
	$(MAKE) -C pf7_invalid_credentials run
	$(MAKE) -C pf8_data_access_control run
	$(MAKE) -C pf9_to_pf12_record_structure run
	$(MAKE) -C pf13_pf14_admin_search run
	$(MAKE) -C nfr02_data_inaccessibility run
	@echo "========================================"
	@echo "All tests completed!"
	@echo "========================================"

# Build and run all tests
test: all run

clean:
	$(MAKE) -C pf1_authentication clean
	$(MAKE) -C pf2_credential_security clean
	$(MAKE) -C pf3_user_types_permissions clean
	$(MAKE) -C pf4_certifications clean
	$(MAKE) -C pf7_invalid_credentials clean
	$(MAKE) -C pf8_data_access_control clean
	$(MAKE) -C pf9_to_pf12_record_structure clean
	$(MAKE) -C pf13_pf14_admin_search clean
	$(MAKE) -C nfr02_data_inaccessibility clean
	@echo "All test directories cleaned."

run-pf1:
	$(MAKE) -C pf1_authentication run

run-pf2:
	$(MAKE) -C pf2_credential_security run

run-pf3:
	$(MAKE) -C pf3_user_types_permissions run

run-pf4:
	$(MAKE) -C pf4_certifications run

run-pf7:
	$(MAKE) -C pf7_invalid_credentials run

run-pf8:
	$(MAKE) -C pf8_data_access_control run

run-pf9-12:
	$(MAKE) -C pf9_to_pf12_record_structure run

run-pf13-14:
	$(MAKE) -C pf13_pf14_admin_search run

run-nfr02:
	$(MAKE) -C nfr02_data_inaccessibility run

help:
	@echo "Makerspace Integration Tests Makefile"
	@echo ""
	@echo "Usage:"
	@echo "  make          - Build all tests"
	@echo "  make all      - Build all tests"
	@echo "  make run      - Run all tests (must build first)"
	@echo "  make test     - Build and run all tests"
	@echo "  make clean    - Clean all test directories"
	@echo ""
	@echo "Individual test targets:"
	@echo "  make run-pf1      - Run PF-1 Authentication tests"
	@echo "  make run-pf2      - Run PF-2 Credential Security tests"
	@echo "  make run-pf3      - Run PF-3 User Types/Permissions tests"
	@echo "  make run-pf4      - Run PF-4 Certifications tests"
	@echo "  make run-pf7      - Run PF-7 Invalid Credentials tests"
	@echo "  make run-pf8      - Run PF-8 Data Access Control tests"
	@echo "  make run-pf9-12   - Run PF-9 to PF-12 Record Structure tests"
	@echo "  make run-pf13-14  - Run PF-13/PF-14 Admin Search tests"
	@echo "  make run-nfr02    - Run NFR-02 Data Inaccessibility tests"
