#-------------------------------------------------------
# $Id: Makefile,v 1.4 2016/08/30 20:08:37 habig Exp $
#
#-------------------------------------------------------
#
# Name of the Main LaTeX document
# (without the .tex extenstion)
MAINDOC	= nova-dataformatsdoc
#
# Program Definitions
#
TEX	 = latex
BIB	 = bibtex
HTML	 = latex2html
DVIPS	 = dvips
PDFLATEX = pdflatex
PS2PDF   = ps2pdf
XDVI	 = xdvi
MAKEINDEX = makeindex
#
# Program Flags
#
TEX_FLAGS	=
BIB_FLAGS	=
HTML_FLAGS	=
PDF_FLAGS	=
PS2PDF_FLAGS    = -dMaxSubsetPct=100 -dCompatibilityLevel=1.2 -dSubsetFonts=true -dEmbedAllFonts=true
MAKEINDEX_FLAGS = 
# DVIPS_FLAGS     =
DVIPS_FLAGS	= -Ppdf
#
# LaTeX Source Paths
#
SRCDIR	= .
FIGDIR	= ./figures
#
# LaTeX Source Files
#
TEXSRC	= $(wildcard $(SRCDIR)/*.tex)
FIGSRC	= $(wildcard $(FIGDIR)/*.ps ) \
	  $(wildcard $(FIGDIR)/*.eps) \
	  $(wildcard $(FIGDIR)/*.fig)
BIBSRC	= $(wildcard $(SRCDIR)/*.bib)
STYSRC	= $(wildcard $(SRCDIR)/*.sty)
#
# If the Bibsrc is not empty
# then we need to generate the bbl database
# So we define it here
#
ifneq ($(strip $(BIBSRC)),)
BBLSRC	= $(MAINDOC).bbl
endif
#=====================================================#
# Display Codes (this is so we can track passes)
#=====================================================#

# Too fancy!  On my black background xterm, this just 
# makes things invisible.  ATH
#MOVE_TO_COL	= @echo -en "\\033[60G"
#SETCOLOR_BLACK	= @echo -en "\\033[0;30m"
#SETCOLOR_RED 	= @echo -en "\\033[0;31m"
#SETCOLOR_GREEN 	= @echo -en "\\033[0;32m"
#SETCOLOR_BLUE	= @echo -en "\\033[0;34m"
MOVE_TO_COL = @echo -en ""
SETCOLOR_BLACK = @echo -en ""
SETCOLOR_RED   = @echo -en ""
SETCOLOR_GREEN = @echo -en ""
SETCOLOR_BLUE  = @echo -en ""
#=====================================================#
# Standard Targets                                    #
#=====================================================#
all :	$(MAINDOC).dvi $(MAINDOC).aux $(TEXSRC)

clean :	
	@rm -f *.aux *.bbl *.blg *.log

proper :
	@rm -f *.aux *.bbl *.blg *.log *.ps *.dvi \
	*.idx *.ilg *.ind *.pdf *.toc 

#-----------------------------------------------------
# Portable Document Format (PDF) Output
#-----------------------------------------------------
pdf :        $(MAINDOC).pdf $(FIGSRC)
#-----------------------------------------------------
# Postscript Output
#-----------------------------------------------------
ps :         $(MAINDOC).ps $(FIGSRC)
postscript : $(MAINDOC).ps $(FIGSRC)
finalps:
	${DVIPS} ${DVIPS_FLAGS} -o ${MAINDOC}.ps ${MAINDOC}.dvi
finalpdf:
	${PS2PDF} ${PS2PDF_FLAGS} ${MAINDOC}.ps ${MAINDOC}.pdf
#-----------------------------------------------------
# Index Generation
#-----------------------------------------------------
index:	$(MAINDOC).aux $(MAINDOC).idx $(MAINDOC).ilg $(MAINDOC).ind
#-----------------------------------------------------
# HTML Output
#-----------------------------------------------------
html :       $(MAINDOC).html $(FIGSRC)
#-----------------------------------------------------
# DVI Output (with X display)
#-----------------------------------------------------
dvi :	$(MAINDOC).dvi
#	@clear
	@$(XDVI) $(MAINDOC) 1> /dev/null &
#	@clear

#=====================================================
# Compilation Rules for LaTeX and BibTeX
#=====================================================

# Note: LaTeX must be run multiple times 
# to get the proper cross referencing from
# the \ref and \cite commands
# To accomplish this we chain from tex->aux->dvi

# To generate a .aux file from a .tex file
%.aux :	%.tex
#	$(MOVE_TO_COL)
	$(SETCOLOR_GREEN)
	@echo "=========================TEX -> AUX PASS=============================="
	$(SETCOLOR_BLACK)
	@$(TEX) $(TEX_FLAGS) $(*F)
	@$(TEX) $(TEX_FLAGS) $(*F)
#	@rm -f $(MAINDOC).dvi

# To generate a .dvi file from a .tex file
%.dvi :	%.aux
#	$(MOVE_TO_COL)
	$(SETCOLOR_BLUE)
	@echo "=========================AUX -> DVI PASS=============================="
	$(SETCOLOR_BLACK)
	@$(TEX) $(TEX_FLAGS) $(*F)


# To generate a .idx file from a .tex file
%.ilg :	%.idx
#	$(MOVE_TO_COL)
	$(SETCOLOR_BLUE)
	@echo "=========================Indexing Pass================================"
	$(SETCOLOR_BLACK)
	@$(MAKEINDEX) $(MAKEINDEX_FLAGS) $(*F)
	@$(TEX) $(TEX_FLAGS) $(*F)

# To generate a .bbl file from a .tex file
# %.bbl : %.bib
#	@$(TEX) $(TEX_FLAGS) $(*F)
#	@$(BIB) $(BIB_FLAGS) $(*F)
#	@$(TEX) $(TEX_FLAGS) $(*F)

# To generate a .bbl file from a .tex file
%.bbl : %.aux
ifneq ($(strip $(BIBSRC)),)
#	$(MOVE_TO_COL)
	$(SETCOLOR_RED)
	@echo "===========================BIBTEX PASS================================"
	$(SETCOLOR_BLACK)
	@$(BIB) $(BIB_FLAGS) $(*F)
	$(SETCOLOR_RED)
	@echo "===========================BIBTEX PASS================================"
	$(SETCOLOR_BLACK)
	@$(TEX) $(TEX_FLAGS) $(*F)
	@$(TEX) $(TEX_FLAGS) $(*F)
endif

# To generate a .ps file from a .dvi file
%.ps : %.dvi
	@$(DVIPS) $(DVIPS_FLAGS) -o $(*F).ps $(*F).dvi

# To generate .html files from a .dvi file
%.html : %.dvi
	@$(HTML) $(HTML_FLAGS) $(*F)	

# To generate a .pdf file from a .tex file
%.pdf : %.tex
	@$(PDFLATEX) $(PDF_FLAGS) $(*F)
ifneq ($(strip $(BIBSRC)),)
	@$(BIB)      $(BIB_FLAGS) $(*F)
endif
	@$(PDFLATEX) $(PDF_FLAGS) $(*F) 
	@$(PDFLATEX) $(PDF_FLAGS) $(*F) 
#
# Dependencies
# DO NOT DELETE
$(MAINDOC).tex : $(TEXSRC) $(FIGSRC) $(STYSRC)
$(MAINDOC).aux : $(TEXSRC) $(FIGSRC) $(STYSRC)
$(MAINDOC).bbl : $(BIBSRC)           $(STYSRC)
$(MAINDOC).pdf : $(TEXSRC) $(FIGSRC) $(STYSRC) $(BBLSRC)
$(MAINDOC).dvi : $(TEXSRC) $(FIGSRC) $(STYSRC) $(BBLSRC)
