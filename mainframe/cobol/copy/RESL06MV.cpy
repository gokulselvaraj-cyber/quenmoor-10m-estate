      * ==================================================================
      * COPYBOOK : RESL06MV - AMER1LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL06MV.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(16).
           05  RESL-VESSEL-NAME           PIC X(40).
           05  RESL-PORT-OF-LOADING       PIC X(5).
           05  RESL-PERIL-CODE            PIC X(4).
           05  RESL-INSURED-NAME          PIC X(60).
           05  RESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESL-BROKER-REF            PIC X(14).
           05  RESL-CARGO-CLASS           PIC X(4).
           05  RESL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESL-LINE-COUNT            PIC S9(9) COMP.
           05  RESL-FILLER          PIC X(23).
