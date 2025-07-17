SEMESTER = s2025
NUM      = 1

HW       = hw$(NUM)
CLASS    = /homes/cs240
PROJ     = $(CLASS)/public/homework/$(SEMESTER)/$(HW)

.PHONY: Makefile
Makefile : $(PROJ)/Makefile
		rm -f Makefile
		cp $(PROJ)/Makefile .

#
# Extra targets to do interesting things...
#

submit: Makefile
		@for n in $$(seq 0 13) ; do $(CLASS)/bin/safe-repo $(SEMESTER) hw$$n ; done
		git checkout master >> .local.git.out || echo
		git add *.c >> .local.git.out || echo
		git add *.h >> .local.git.out || echo
		git commit -a -m "Submission for homework $(HW)" >> .local.git.out || echo
		git push origin master

verify: Makefile
		~cs240/bin/sub-verify $(SEMESTER) $(HW)
