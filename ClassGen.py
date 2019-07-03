import os

while(1):
    print 'Name of the class?'
    Directory = raw_input()
    # resolve windows line feeding weirdness
    weird_CR = Directory.find('\r')
    if(weird_CR > -1):
        # print 'HEEEEEENK!'
        Directory = Directory[0:len(Directory) - 1]
    
    if(Directory == "exit"):
        exit()
    index = Directory.rfind('/')
    if(index < 0):
        print "HEEEENK!"
        Classname = Directory
    else:
        Classname = Directory[index+1:]
    os.makedirs(Directory)
    Classheader = open(Directory + '/' + Classname + '.h',"w+")
    # Fill the file with the standard c++ class header file contents.
    Classheader.write("#ifndef " + Classname.upper() + "_H\n#define " + Classname.upper() + "_H\n")
    Classheader.write("\nclass "  + Classname + "\n{\n\tpublic:\n\t" + Classname + "();\n\t~" + Classname + "();\n\t\n\tprotected:\n\t\n\tprivate:\n\t\n};")
    Classheader.write("\n\n#endif")
    Classheader.close()
    Classsource = open(Directory + '/' + Classname + '.cpp',"w+")
    # Fill the file with the standard c++ class source file contents.
    Classsource.write("#include \"" + Classname + ".h\"\n\n")
    Classsource.write(Classname + "::" + Classname + "()\n{\n\t\n}\n\n")
    Classsource.write(Classname + "::~" + Classname + "()\n{\n\t\n}")
    Classsource.close()
    

