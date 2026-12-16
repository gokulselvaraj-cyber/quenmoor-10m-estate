      * ==================================================================
      * COPYBOOK : CARC00RK - EMEA CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC00RK.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(10).
           05  CARC-LINE-COUNT            PIC S9(9) COMP.
           05  CARC-EXPIRY-DATE           PIC 9(8).
           05  CARC-EXPIRY-DATE-R REDEFINES CARC-EXPIRY-DATE.
               10  CARC-YYYY  PIC 9(4).
               10  CARC-MM    PIC 99.
               10  CARC-DD    PIC 99.
           05  CARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARC-VOYAGE-REF            PIC X(16).
           05  CARC-CREATED-TS            PIC X(26).
           05  CARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARC-FILLER          PIC X(24).
