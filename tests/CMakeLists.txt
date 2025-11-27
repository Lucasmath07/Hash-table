# [1] This function set properties for a test passed as argument.
set (passRegex "^Test passed" "^All ok")

function(add_custom_test TEST_NAME EXECUTABLE_NAME)
    # Capture all additional arguments as source files for the executable
    set(TEST_SOURCE ${ARGN})  # ${ARGN} captures all remaining arguments

    # Create the executable for the test
    add_executable(${EXECUTABLE_NAME} ${TEST_SOURCE})

    # Define default properties for the test executables
    set_target_properties(${EXECUTABLE_NAME} PROPERTIES
        CXX_STANDARD 17
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/tests
    )

    # Add location where we find the library includes (headers)
    target_include_directories(${EXECUTABLE_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/lib)
    target_include_directories(${EXECUTABLE_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)
    target_link_libraries( ${EXECUTABLE_NAME} PRIVATE ${LIB_NAME})

    # Define compilation properties
    target_compile_options(${EXECUTABLE_NAME} PRIVATE -Wall -pedantic -O3)

    # Register the test with CTest using the proper name
    add_test(NAME "${TEST_NAME}" COMMAND $<TARGET_FILE:${EXECUTABLE_NAME}>)

    # Define PASS_REGULAR_EXPRESSION for the test output
    set_property(TEST "${TEST_NAME}" 
                  PROPERTY PASS_REGULAR_EXPRESSION "${passRegex}")
endfunction()

# [2] Define list of tests to perform
add_custom_test("empty()" initial_state acc_db.cpp initial_state.cpp)
add_custom_test("insertion()" inserting_accounts acc_db.cpp inserting_accounts.cpp)
add_custom_test("operator[]() retrieve" op_brackets_rhs acc_db.cpp op_brackets_retrieving.cpp)
add_custom_test("operator[]() assign 1" op_brackets_lhs acc_db.cpp op_brackets_assigning.cpp)
add_custom_test("operator[]() assign 2" op_brackets_lhs_2 op_brackets_assigning_2.cpp)
add_custom_test("at() retrieve" op_at_rhs acc_db.cpp op_at_retrieving.cpp)
add_custom_test("at() assign 1" op_at_lhs acc_db.cpp op_at_assigning.cpp)
add_custom_test("at() assign 2" op_at_lhs_2 op_at_assigning_2.cpp)
add_custom_test("at() exception" op_at_exception op_at_exception.cpp)
add_custom_test("Copy Ctro." copy_ctro copy_constructor.cpp)
add_custom_test("Initialize Ctro." initialize_ctro initialize_constructor.cpp)
add_custom_test("Assignment operator" assign_op assign_operator.cpp)
add_custom_test("Assignment initilizer" assign_initializer assign_initializer.cpp)
add_custom_test("Regular insert" insert_basic insert_basic.cpp)
add_custom_test("Insert updating" insert_update insert_updating.cpp)
add_custom_test("Regular retrieve" retrive_basic retrieve_basic.cpp)
add_custom_test("Erase existing" erase_existing erase_existing.cpp)
add_custom_test("Erase no existing" erase_no_existing erase_no_existing.cpp)
add_custom_test("Rehash" rehash rehash.cpp)
add_custom_test("Count" count count.cpp)
add_custom_test("Clear" clear clear.cpp)
