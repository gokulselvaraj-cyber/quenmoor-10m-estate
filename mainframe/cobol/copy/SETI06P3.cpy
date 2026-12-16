      * ==================================================================
      * COPYBOOK : SETI06P3 - NORDIC1INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI06P3.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(10).
           05  SETI-QUANTITY              PIC S9(9) COMP.
           05  SETI-LINE-COUNT            PIC S9(9) COMP.
           05  SETI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETI-UPDATED-TS            PIC X(26).
           05  SETI-CARGO-CLASS           PIC X(4).
           05  SETI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETI-PORT-OF-DISCHARGE     PIC X(5).
           05  SETI-BROKER-REF            PIC X(14).
           05  SETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETI-FILLER          PIC X(31).
