      * ==================================================================
      * COPYBOOK : MANI02YZ - IBERIA INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI02YZ.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(16).
           05  MANI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANI-STATUS-CODE           PIC X(3).
           05  MANI-VOYAGE-REF            PIC X(16).
           05  MANI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANI-CONTACT-EMAIL         PIC X(80).
           05  MANI-COUNTRY-CODE          PIC X(2).
           05  MANI-FILLER          PIC X(27).
