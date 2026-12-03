
# will return all text that is between two C comment tags
# // <name> HEAD
# // <name> TAIL
#
# To change name, set the variable name with -v name="name" in the cmd.

BEGIN { 
	if ((name=="") && (name==0)) print "AWK capture_tagged_section.awk : ERR TAG NAME NOT SET";
	in_tags = 0;
}

match($0, "\\/\\/ " name " TAIL") {
	exit;
}

# only prints lines between tags
in_tags { print; } { }

match($0, "\\/\\/ " name " HEAD") {
	in_tags = 1;
}
