      * ==================================================================
      * COPYBOOK : BORP071L - NORDIC1PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP071L.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(16).
           05  BORP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-PERIL-CODE            PIC X(4).
           05  BORP-TREATY-REF            PIC X(12).
           05  BORP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORP-CONTACT-EMAIL         PIC X(80).
           05  BORP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORP-QUANTITY              PIC S9(9) COMP.
           05  BORP-FILLER          PIC X(25).
