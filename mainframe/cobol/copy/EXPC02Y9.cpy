      * ==================================================================
      * COPYBOOK : EXPC02Y9 - IBERIA CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC02Y9.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(12).
           05  EXPC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPC-EFFECTIVE-DATE        PIC 9(8).
           05  EXPC-EFFECTIVE-DATE-R REDEFINES EXPC-EFFECTIVE-DATE.
               10  EXPC-YYYY  PIC 9(4).
               10  EXPC-MM    PIC 99.
               10  EXPC-DD    PIC 99.
           05  EXPC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPC-LINE-COUNT            PIC S9(9) COMP.
           05  EXPC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPC-BROKER-REF            PIC X(14).
           05  EXPC-FILLER          PIC X(25).
