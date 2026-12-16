      * ==================================================================
      * COPYBOOK : CARL039K - IBERIA LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL039K.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(10).
           05  CARL-APPROVED-FLAG         PIC X.
           05  CARL-TREATY-REF            PIC X(12).
           05  CARL-STATUS-CODE           PIC X(3).
           05  CARL-VESSEL-NAME           PIC X(40).
           05  CARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARL-CONTACT-EMAIL         PIC X(80).
           05  CARL-QUANTITY              PIC S9(9) COMP.
           05  CARL-PORT-OF-DISCHARGE     PIC X(5).
           05  CARL-FILLER          PIC X(24).
