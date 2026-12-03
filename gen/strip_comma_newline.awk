# remove the newline after comma
# printf is used to print the line without a comma
/,$/ { printf("%s", $0); next } { print $0 }

