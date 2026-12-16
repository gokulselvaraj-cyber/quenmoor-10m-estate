      * ==================================================================
      * COPYBOOK : RESL012V - EMEA LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL012V.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(12).
           05  RESL-BROKER-REF            PIC X(14).
           05  RESL-EFFECTIVE-DATE        PIC 9(8).
           05  RESL-EFFECTIVE-DATE-R REDEFINES RESL-EFFECTIVE-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-CARGO-CLASS           PIC X(4).
           05  RESL-PRIORITY              PIC S9(9) COMP.
           05  RESL-UPDATED-TS            PIC X(26).
           05  RESL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESL-SETTLEMENT-DATE       PIC 9(8).
           05  RESL-SETTLEMENT-DATE-R REDEFINES RESL-SETTLEMENT-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-FILLER          PIC X(23).
