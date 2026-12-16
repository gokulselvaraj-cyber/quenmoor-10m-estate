      * ==================================================================
      * COPYBOOK : PORC00H2 - CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC00H2.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(16).
           05  PORC-QUANTITY              PIC S9(9) COMP.
           05  PORC-PERIL-CODE            PIC X(4).
           05  PORC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORC-PORT-OF-DISCHARGE     PIC X(5).
           05  PORC-INSURED-NAME          PIC X(60).
           05  PORC-SETTLEMENT-DATE       PIC 9(8).
           05  PORC-SETTLEMENT-DATE-R REDEFINES PORC-SETTLEMENT-DATE.
               10  PORC-YYYY  PIC 9(4).
               10  PORC-MM    PIC 99.
               10  PORC-DD    PIC 99.
           05  PORC-TREATY-REF            PIC X(12).
           05  PORC-CARGO-CLASS           PIC X(4).
           05  PORC-BROKER-REF            PIC X(14).
           05  PORC-CURRENCY-CODE         PIC X(3).
           05  PORC-FILLER          PIC X(30).
