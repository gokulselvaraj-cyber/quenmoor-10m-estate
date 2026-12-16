      * ==================================================================
      * COPYBOOK : RESL04YV - LEVANT LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL04YV.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(10).
           05  RESL-TREATY-REF            PIC X(12).
           05  RESL-APPROVED-FLAG         PIC X.
           05  RESL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESL-PORT-OF-LOADING       PIC X(5).
           05  RESL-REMARKS               PIC X(120).
           05  RESL-CURRENCY-CODE         PIC X(3).
           05  RESL-FILLER          PIC X(23).
