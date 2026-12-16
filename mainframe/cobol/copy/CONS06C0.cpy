      * ==================================================================
      * COPYBOOK : CONS06C0 - AMER1STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS06C0.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-INSURED-NAME          PIC X(60).
           05  CONS-TREATY-REF            PIC X(12).
           05  CONS-CARGO-CLASS           PIC X(4).
           05  CONS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONS-VESSEL-NAME           PIC X(40).
           05  CONS-FILLER          PIC X(16).
