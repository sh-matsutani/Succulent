MAKE = make
include ./Makehead

all:
	cd basictools;		$(MAKE) 
	cd square;		$(MAKE) 
	cd Succulent;		$(MAKE)


clean: pdfclean
	cd basictools;		$(MAKE) clean
	cd square;		$(MAKE) clean
	cd Succulent;		$(MAKE) clean

distclean: pdfclean
	cd basictools;		$(MAKE) distclean
	cd square;		$(MAKE) distclean
	cd Succulent;		$(MAKE) distclean

# For printing the sources (pdf in each directory)
pdf:
	cd basictools;			$(MAKE) pdf
	cd square;			$(MAKE) pdf
	cd Succulent;			$(MAKE) pdf
pdfclean:
	cd basictools;			$(MAKE) pdfclean
	cd square;			$(MAKE) pdfclean
	cd Succulent;			$(MAKE) pdfclean
