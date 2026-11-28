MAKE = make

default:
	cd src; $(MAKE) -k
	cd test; $(MAKE) -k

clean: pdfclean
	cd src; $(MAKE) clean
	cd test; $(MAKE) clean

distclean: pdfclean
	cd src; $(MAKE) distclean
	cd test; $(MAKE) distclean

# For printing the sources (pdf in each directory)
pdf:
	cd src;			$(MAKE) pdf
pdfclean:
	cd src;			$(MAKE) pdfclean
