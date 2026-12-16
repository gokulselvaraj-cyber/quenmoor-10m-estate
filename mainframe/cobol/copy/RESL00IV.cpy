      * ==================================================================
      * COPYBOOK : RESL00IV - LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL00IV.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(12).
           05  RESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESL-REMARKS               PIC X(120).
           05  RESL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESL-PERIL-CODE            PIC X(4).
           05  RESL-APPROVED-FLAG         PIC X.
           05  RESL-SETTLEMENT-DATE       PIC 9(8).
           05  RESL-SETTLEMENT-DATE-R REDEFINES RESL-SETTLEMENT-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-CARGO-CLASS           PIC X(4).
           05  RESL-FILLER          PIC X(23).
