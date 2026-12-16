      * ==================================================================
      * COPYBOOK : DEDB06RJ - NORDIC1BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB06RJ.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(10).
           05  DEDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDB-VESSEL-NAME           PIC X(40).
           05  DEDB-CARGO-CLASS           PIC X(4).
           05  DEDB-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDB-CREATED-TS            PIC X(26).
           05  DEDB-PORT-OF-LOADING       PIC X(5).
           05  DEDB-CANCELLED-FLAG        PIC X.
           05  DEDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDB-INSURED-NAME          PIC X(60).
           05  DEDB-FILLER          PIC X(23).
