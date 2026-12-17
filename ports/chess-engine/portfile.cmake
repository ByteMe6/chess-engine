vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO ByteMe6/chess-engine
    REF "v${VERSION}"
    SHA512 ee92d773f9c184af05dcf1097477c3e9b9d902f0f37a9d1e761de80970fa8e98a9af02c196ac9d9b3f685b870f5a169d8ea9dadbbff61ce4f06641170a5f6b79
    HEAD_REF master
)

file(INSTALL "${SOURCE_PATH}/include/" DESTINATION "${CURRENT_PACKAGES_DIR}/include")

vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE")
