      * ==================================================================
      * COPYBOOK : CONH07V0 - GULF1HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH07V0.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(12).
           05  CONH-CREATED-TS            PIC X(26).
           05  CONH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONH-PORT-OF-DISCHARGE     PIC X(5).
           05  CONH-STATUS-CODE           PIC X(3).
           05  CONH-VESSEL-NAME           PIC X(40).
           05  CONH-PRIORITY              PIC S9(9) COMP.
           05  CONH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONH-CARGO-CLASS           PIC X(4).
           05  CONH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-VOYAGE-REF            PIC X(16).
           05  CONH-CURRENCY-CODE         PIC X(3).
           05  CONH-APPROVED-FLAG         PIC X.
           05  CONH-FILLER          PIC X(28).
