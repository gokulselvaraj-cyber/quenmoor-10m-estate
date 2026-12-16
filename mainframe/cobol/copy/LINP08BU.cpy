      * ==================================================================
      * COPYBOOK : LINP08BU - GULF1PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP08BU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(10).
           05  LINP-TREATY-REF            PIC X(12).
           05  LINP-CONTACT-EMAIL         PIC X(80).
           05  LINP-PORT-OF-LOADING       PIC X(5).
           05  LINP-BROKER-REF            PIC X(14).
           05  LINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINP-APPROVED-FLAG         PIC X.
           05  LINP-FILLER          PIC X(34).
