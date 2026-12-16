      * ==================================================================
      * COPYBOOK : RATO084G - GULF1OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO084G.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(10).
           05  RATO-TREATY-REF            PIC X(12).
           05  RATO-VOYAGE-REF            PIC X(16).
           05  RATO-APPROVED-FLAG         PIC X.
           05  RATO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATO-CANCELLED-FLAG        PIC X.
           05  RATO-CARGO-CLASS           PIC X(4).
           05  RATO-PRIORITY              PIC S9(9) COMP.
           05  RATO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATO-VESSEL-NAME           PIC X(40).
           05  RATO-FILLER          PIC X(32).
