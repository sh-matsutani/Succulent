MAKE = make

all:
	cd square;	$(MAKE) 
	cd squareadd;	$(MAKE) 


clean: pdfclean
	cd square;	$(MAKE) clean
	cd squareadd;	$(MAKE) clean

distclean: pdfclean
	cd square;	$(MAKE) distclean
	cd squareadd;	$(MAKE) distclean

# For printing the sources (pdf in each directory)
pdf:
	cd square;			$(MAKE) pdf
	cd squareadd;			$(MAKE) pdf
pdfclean:
	cd square;			$(MAKE) pdfclean
	cd squareadd;			$(MAKE) pdfclean
