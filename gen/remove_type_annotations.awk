# script to remove the type annotation within function bodies
BEGIN {
	if ((struct=="") && (struct==0)) print "AWK : ERR STRUCT NAME NOT SET";
	in_function = 0;
}

/\{/ { in_function = 1 }
/\}/ { in_function = 0 }

in_function {
    gsub("((const|cb_uint|struct " struct "|type)\\s?\\*?)", "");
    gsub(/self/, "\\&(self->nested)");
}

{ print }
