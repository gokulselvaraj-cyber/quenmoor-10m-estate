      * ==================================================================
      * COPYBOOK : RESL026V - AMER LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL026V.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(16).
           05  RESL-SETTLEMENT-DATE       PIC 9(8).
           05  RESL-SETTLEMENT-DATE-R REDEFINES RESL-SETTLEMENT-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESL-CARGO-CLASS           PIC X(4).
           05  RESL-PORT-OF-DISCHARGE     PIC X(5).
           05  RESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESL-EFFECTIVE-DATE        PIC 9(8).
           05  RESL-EFFECTIVE-DATE-R REDEFINES RESL-EFFECTIVE-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-VOYAGE-REF            PIC X(16).
           05  RESL-SURVEYOR-REF          PIC X(12).
           05  RESL-FILLER          PIC X(23).
