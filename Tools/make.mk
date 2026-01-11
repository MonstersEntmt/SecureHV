Tools/Bin/dist-$(ARCH)/ImgGen:
	$(MAKESAFE) --no-print-directory CONFIG=dist -C Tools/ ImgGen

.PHONY: Tools/ImgGen
Tools/ImgGen: Tools/Bin/dist-$(ARCH)/ImgGen

.PHONY: Tools
Tools: Tools/ImgGen

IMGGEN := Tools/Bin/dist-$(ARCH)/ImgGen