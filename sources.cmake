set(BARETUI_C_SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/src/Widget.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Screen.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Engine.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Widgets/Label.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Widgets/Checkbox.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Widgets/RadioButton.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Widgets/VLine.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Widgets/HLine.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Widgets/Button.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Widgets/Selector.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Widgets/SpinBox.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Containers/Container.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Containers/Panel.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Containers/ColumnGroup.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Containers/ViewFlipper.c"
        "${CMAKE_CURRENT_LIST_DIR}/src/Containers/TabContainer.c"
)

set(BARETUI_INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/inc")
