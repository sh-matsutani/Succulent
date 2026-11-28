MAKE = make

all:
	cd iparams;		$(MAKE) -k
	cd basicutils;		$(MAKE) -k


clean: pdfclean
	cd iparams;		$(MAKE) clean
	cd basicutils;		$(MAKE) clean

distclean: pdfclean
	cd iparams;		$(MAKE) distclean
	cd basicutils;		$(MAKE) distclean
	rm -f include/*
	rm -f lib/*

# For printing the sources (pdf in each directory)
pdf:
	cd iparams;			$(MAKE) pdf
	cd basicutils;			$(MAKE) pdf
	cd definition;			$(MAKE) pdf
pdfclean:
	cd iparams;			$(MAKE) pdfclean
	cd basicutils;			$(MAKE) pdfclean
	cd definition;			$(MAKE) pdfclean
