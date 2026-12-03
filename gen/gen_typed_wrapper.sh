
if [[ -z "$1" ]] then
	echo "need base file name as first argument"
	exit 1
fi

if [[ -z "$2" ]] then
	echo "need struct name as second argument"
	exit 2
fi

BASE_FILE=$1
BASE_FILE_UP=$(echo ${BASE_FILE} | tr a-z A-Z)

STRUCT=$2
STRUCT_UP=$(echo ${STRUCT} | tr a-z A-Z)

OUT_FILE_NAME="${BASE_FILE}_typed_wrapper"
OUT_FILE_NAME_UP=$(echo ${OUT_FILE_NAME} | tr a-z A-Z)


# the purpose of this script is to take an existing declaration file for a struct and its associated functions,
# following the same structure as csb_array.h for example.
# A wrapper struct with a different name will be declared.
# It will declare a new function for each original function, which acts as a wrapper with some types conversion.
# Each macro will have a type argument and a typename argument
# (type is the actual type, for example "struct point", and the second will be what will be added to the functions and struct names,
# so it must not contain any space, for examples "point")

# directory this script is in
CWD=$(dirname $(realpath $0))

# project root
PROJECT_DIR="${CWD}/../"

mkdir -p "${PROJECT_DIR}/.tmp/"
mkdir -p "${PROJECT_DIR}/inc/gen/"

# working file
# this document contains prepared text for both function definition and declaration
WF="${PROJECT_DIR}/.tmp/${BASE_FILE}_typed_func_staging"

# copy the function declaration of the base file, sandwiched between specific comments
awk -v name="FUNC DEF" -f "${CWD}/capture_tagged_section.awk" "${PROJECT_DIR}/inc/${BASE_FILE}.h" > "${WF}"

# add macro definition
# sed -i '1s/^/#define CSB_TYPED_ARRAY_DEC(type)\n/' "${WF}"
# add struct declaration (type will be added with another command
# sed -i '2s/^/struct csb_array;\n/' "${WF}"



# ┌──────────────────────────────────────────────────────────────────────────┐
# │ preparing the formatting                                                 │
# └──────────────────────────────────────────────────────────────────────────┘

# make all functions declaration take one line
# (assuming the function is split at the commas, followed immediately by a newline
awk -i inplace -f "${CWD}/strip_comma_newline.awk" "${WF}"
# remove ugly tabulation that might be present from previous step
sed -i -E "s/	//g" "${WF}"
# remove ugly multi spaces that might be present from previous step
sed -i -E "s/\s{2,}/ /g" "${WF}"
# remove comments
awk -i inplace -f "${CWD}/remove_comments.awk" "${WF}"



# ┌──────────────────────────────────────────────────────────────────────────┐
# │ modifying the functions                                                  │
# └──────────────────────────────────────────────────────────────────────────┘

# replace void pointers with type pointers
sed -i -E "s/void(\s?\*)/type\1/" "${WF}"

# append the type name to all functions, and add the body at the same time
# the body calls the original function and returns whatever it does
# group 1 : all the left part of the function up to csb_array (included)
# group 2 : the return type of the function (excluding wheter it's a pointer or not)
# group 3 : the left name part of the function up to csb_array (included)
# group 4 : all the right part of the function after csb_array (excluded)
sed -i -E "s/((type|int|enum csb_err)\s?\*?\s?(_?${STRUCT}))(\w+\(.*\);)/\1_##typename##\4\n{\n\treturn \3\4;\n}\n/" "${WF}"
# separate version for void returning functions, to not add a return statement in the body
sed -i -E "s/((void)\s?\*?\s?(_?${STRUCT}))(\w+\(.*\);)/\1_##typename##\4\n{\n\t\3\4;\n}\n/" "${WF}"
# remove type annotations in function bodies
awk -v struct=${STRUCT} -i inplace -f "${CWD}/remove_type_annotations.awk" "${WF}"
# append the type name to all structs refs
sed -i -E "s/(struct ${STRUCT})/\1_##typename/" "${WF}"


# at this point, every function should look like this, supposing this is the typed wrapper macro for csb_array :
#
# cb_uint csb_array_##type##_get_memory_size(struct csb_array_##type *self); 
# {
# csb_array_get_memory_size(self);
# }
#
# It is halfway between declaration and definition.
# The final steps will be done on separate files.


# ┌──────────────────────────────────────────────────────────────────────────┐
# │ function declaration file                                                │
# └──────────────────────────────────────────────────────────────────────────┘

# working file
WF2="${PROJECT_DIR}/.tmp/${BASE_FILE}_typed_func_dec"

# create declaration file by removing definitions
awk -f "${CWD}/remove_bodies.awk" "${WF}" > "${WF2}"

# add macro definition
sed -i "1s/^/#define ${STRUCT_UP}_TYPED_DEC(type, typename)\n/" "${WF2}"
# add struct declaration 
sed -i "2s/^/struct ${STRUCT}_##typename {struct ${STRUCT} nested;};\n/" "${WF2}"
# sed -i "2s/^/struct ${STRUCT}_##typename;\n/" "${WF2}"

awk -i inplace -f "${CWD}/add_trailing_backslash.awk" "${WF2}"




# ┌──────────────────────────────────────────────────────────────────────────┐
# │ function definition file                                                 │
# └──────────────────────────────────────────────────────────────────────────┘

# working file
WF2="${PROJECT_DIR}/.tmp/${BASE_FILE}_typed_func_def"

# create definition file by removing semicolons
sed -E "s/\);/\)/" "${WF}" > ${WF2}
# add macro definition
sed -i "1s/^/#define ${STRUCT_UP}_TYPED_DEF(type, typename)\n/" "${WF2}"

awk -i inplace -f "${CWD}/add_trailing_backslash.awk" "${WF2}"



# ┌──────────────────────────────────────────────────────────────────────────┐
# │ assembling all parts into final header                                   │
# └──────────────────────────────────────────────────────────────────────────┘

# now generate the correct initialization macros

WF="${PROJECT_DIR}/.tmp/${BASE_FILE}_typed_initialising_macros"

awk -v name="INITIALISER DEF" -f "${CWD}/capture_tagged_section.awk" "${PROJECT_DIR}/inc/${BASE_FILE}.h" > "${WF}"

# strip the line ending backslashes
sed -i -E 's/\\s*$//' "${WF}"
# removes the original init
awk -i inplace -f "${CWD}/remove_bodies.awk" "${WF}"
# remame the macros and redefine it
sed -i -E "s/(#define\\s*)${STRUCT}_init(.*\\(.*\\))/\\1${STRUCT}_typed_init\\2 {.nested = ${STRUCT}_init\\2}/" "${WF}"


# Finally, we assemble the generated header

WF="${PROJECT_DIR}/inc/gen/${OUT_FILE_NAME}.h"

cat "${CWD}/typed_array_top.txt" > "${WF}"

echo -e "#ifndef __${OUT_FILE_NAME_UP}_H" >> "${WF}"
echo -e "#define __${OUT_FILE_NAME_UP}_H" >> "${WF}"
echo -e "#include \"${BASE_FILE}.h\"" >> "${WF}"

echo -e "////////////////////////////////////////////////////////////////////////" >> "${WF}"
echo -e "// Warning : This file is generated by scripts. Do not edit manually. //" >> "${WF}"
echo -e "////////////////////////////////////////////////////////////////////////" >> "${WF}"
echo -e "\n\n" >> "${WF}"

cat "${PROJECT_DIR}/.tmp/${BASE_FILE}_typed_initialising_macros" >> "${WF}"
echo -e "\n\n" >> "${WF}"

cat "${PROJECT_DIR}/.tmp/${BASE_FILE}_typed_func_def" >> "${WF}"
echo -e "\n\n" >> "${WF}"
cat "${PROJECT_DIR}/.tmp/${BASE_FILE}_typed_func_dec" >> "${WF}"
echo -e "\n\n" >> "${WF}"

cat "${CWD}/typed_array_bottom.txt" >> "${WF}"

echo "done generating typed wrapper for file ${BASE_FILE}, struct ${STRUCT}"

exit 0

