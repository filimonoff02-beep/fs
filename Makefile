C_FILES = tests.c fs_c_sharp_func.c fs_common_func.c fs_sprintf.c fs_sscanf.c fs_string.c fs_strtold.c
LIB_OBJ_DIR = ./objectFiles
TESTS_DIR = ./tests
GCOV_REPORT_DIR = gcov_report
FILES_TO_MOVE_LIB = fs_c_sharp_func.o fs_common_func.o fs_sprintf.o fs_sscanf.o fs_string.o fs_strtold.o
FILES_TO_MOVE_TEST = run_tests
FILES_TO_MOVE_GCOV1 = coverage_report.css coverage_report.functions.html coverage_report.html coverage_report.fs_c_sharp_func.c.2c2e5a7d37e95318a0aaa2c093487d73.html coverage_report.fs_common_func.c.b23375c44d9fadea4fe0c45ff1696e30.html 
FILES_TO_MOVE_GCOV2 = coverage_report.fs_sprintf.c.d48796c271a97218a28d48f3d8c3cdab.html coverage_report.fs_sscanf.c.26209775c8d954f4ea69384603d70fdf.html coverage_report.fs_string.c.979e155aaa427079f907ea1e9d77efad.html
FILES_TO_MOVE_GCOV3 = coverage_report.fs_strtold.c.b9703be2815cc360337878520251cb36.html
FILES_TO_MOVE_GCOV4 = run_tests-fs_c_sharp_func.gcda run_tests-fs_c_sharp_func.gcno run_tests-fs_common_func.gcda run_tests-fs_common_func.gcno run_tests-fs_sprintf.gcda run_tests-fs_sprintf.gcno
FILES_TO_MOVE_GCOV5 = run_tests-fs_sscanf.gcda run_tests-fs_sscanf.gcno run_tests-fs_string.gcda run_tests-fs_string.gcno run_tests-fs_strtold.gcda run_tests-fs_strtold.gcno run_tests

all: fs_string.a


fs_string.a:
	gcc -Wall -Werror -Wextra -c fs_c_sharp_func.c -o fs_c_sharp_func.o
	gcc -Wall -Werror -Wextra -c fs_common_func.c -o fs_common_func.o
	gcc -Wall -Werror -Wextra -c fs_sprintf.c -o fs_sprintf.o
	gcc -Wall -Werror -Wextra -c fs_sscanf.c -o fs_sscanf.o
	gcc -Wall -Werror -Wextra -c fs_string.c -o fs_string.o
	gcc -Wall -Werror -Wextra -c fs_strtold.c -o fs_strtold.o
	@mv $(FILES_TO_MOVE_LIB) $(LIB_OBJ_DIR)
	ar r fs_string.a $(LIB_OBJ_DIR)/*.o


test:
	gcc -Wall -Werror -Wextra $(C_FILES) -lcheck -lm -lsubunit -o run_tests
	@mv $(FILES_TO_MOVE_TEST) $(TESTS_DIR)


gcov_report: test
	gcc -Wall -Werror -Wextra $(C_FILES) -lcheck -lm -lsubunit -fprofile-arcs -ftest-coverage -o run_tests
	./run_tests
	rm -f run_tests-tests.gcda run_tests-tests.gcno
	gcovr -r . --html --html-details -o coverage_report.html
	@mv $(FILES_TO_MOVE_GCOV1) $(GCOV_REPORT_DIR)
	@mv $(FILES_TO_MOVE_GCOV2) $(GCOV_REPORT_DIR)
	@mv $(FILES_TO_MOVE_GCOV3) $(GCOV_REPORT_DIR)
	@mv $(FILES_TO_MOVE_GCOV4) $(GCOV_REPORT_DIR)
	@mv $(FILES_TO_MOVE_GCOV5) $(GCOV_REPORT_DIR)


clean:
	rm -f *.a
	rm -f *.o *.css *.html *.gcda *.gcno run_tests
	rm -f $(LIB_OBJ_DIR)/*.o
	rm -f ./$(GCOV_REPORT_DIR)/*.css
	rm -f ./$(GCOV_REPORT_DIR)/c*.html
	rm -f ./$(GCOV_REPORT_DIR)/*.gcda
	rm -f ./$(GCOV_REPORT_DIR)/*.gcno
	rm -f ./$(GCOV_REPORT_DIR)/run_tests
	rm -f $(TESTS_DIR)/run_tests
