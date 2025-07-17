SEMESTER = s2025
NUM      = 0

HW       = hw$(NUM)
CLASS    = /homes/cs240
PROJ     = $(CLASS)/public/homework/$(SEMESTER)/$(HW)

Makefile: $(PROJ)/Makefile
	rm -f Makefile
	cp $(PROJ)/Makefile .

#
# Extra targets to do interesting things...
#

.PHONY: git
git: Makefile
	git checkout master >> .local.git.out || echo
	git add *.c >> .local.git.out || echo
	git add *.h >> .local.git.out || echo
	git add answers >> .local.git.out || echo
	git commit -a -m "Commit homework $(HW)" >> .local.git.out || echo
	git push origin master

.PHONY: submit
submit: Makefile
	git checkout master >> .local.git.out || echo
	git add *.c  >> .local.git.out || echo
	git add *.h  >> .local.git.out || echo
	git add answers >> .local.git.out || echo
	git commit --allow-empty -a -m "Submission for homework $(HW)" >> .local.git.out || echo
	git push origin master

.PHONY: verify
verify: Makefile
	~cs240/bin/sub-verify $(SEMESTER) $(HW)

