# remove bodies
BEGIN { in_function = 0; leave_function = 0 }

/\{/ { in_function = 1; next;}
# delays actually leaving the function so the line is still deleted
/\}/ { in_function = 0; next;}

in_function {
	# delete all lines inside a function body
	next;
}
{ print }
