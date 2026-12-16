      * ==================================================================
      * COPYBOOK : RESC008V - CARGO RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESC008V.
           05  RESC-REC-TYPE        PIC X(2).
           05  RESC-RESERVE-NO            PIC X(12).
           05  RESC-CARGO-REF             PIC X(12).
           05  RESC-APPROVED-FLAG         PIC X.
           05  RESC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESC-BROKER-REF            PIC X(14).
           05  RESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESC-CREATED-TS            PIC X(26).
           05  RESC-SETTLEMENT-DATE       PIC 9(8).
           05  RESC-SETTLEMENT-DATE-R REDEFINES RESC-SETTLEMENT-DATE.
               10  RESC-YYYY  PIC 9(4).
               10  RESC-MM    PIC 99.
               10  RESC-DD    PIC 99.
           05  RESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESC-EXPIRY-DATE           PIC 9(8).
           05  RESC-EXPIRY-DATE-R REDEFINES RESC-EXPIRY-DATE.
               10  RESC-YYYY  PIC 9(4).
               10  RESC-MM    PIC 99.
               10  RESC-DD    PIC 99.
           05  RESC-PORT-OF-LOADING       PIC X(5).
           05  RESC-FILLER          PIC X(23).
