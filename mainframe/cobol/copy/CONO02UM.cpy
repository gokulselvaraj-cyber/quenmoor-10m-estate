      * ==================================================================
      * COPYBOOK : CONO02UM - IBERIA OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO02UM.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(16).
           05  CONO-PRIORITY              PIC S9(9) COMP.
           05  CONO-CONTACT-EMAIL         PIC X(80).
           05  CONO-TREATY-REF            PIC X(12).
           05  CONO-CANCELLED-FLAG        PIC X.
           05  CONO-APPROVED-FLAG         PIC X.
           05  CONO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-CREATED-TS            PIC X(26).
           05  CONO-FILLER          PIC X(38).
