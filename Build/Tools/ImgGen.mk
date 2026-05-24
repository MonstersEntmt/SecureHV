Tools/Bin/dist-$(ARCH)/ImgGen:
	$(call RUNMAKE,WORKSPACE=Tools CONFIG=dist ImgGen)

.PHONY: Tools/ImgGen
Tools/ImgGen: Tools/Bin/dist-$(ARCH)/ImgGen

IMGGEN := Tools/Bin/dist-$(ARCH)/ImgGen