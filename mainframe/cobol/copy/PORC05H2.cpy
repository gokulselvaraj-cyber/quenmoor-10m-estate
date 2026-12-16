      * ==================================================================
      * COPYBOOK : PORC05H2 - EMEA1CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC05H2.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(10).
           05  PORC-SETTLEMENT-DATE       PIC 9(8).
           05  PORC-SETTLEMENT-DATE-R REDEFINES PORC-SETTLEMENT-DATE.
               10  PORC-YYYY  PIC 9(4).
               10  PORC-MM    PIC 99.
               10  PORC-DD    PIC 99.
           05  PORC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORC-QUANTITY              PIC S9(9) COMP.
           05  PORC-COUNTRY-CODE          PIC X(2).
           05  PORC-CURRENCY-CODE         PIC X(3).
           05  PORC-LIEN-FLAG             PIC X.
           05  PORC-PORT-OF-DISCHARGE     PIC X(5).
           05  PORC-LINE-COUNT            PIC S9(9) COMP.
           05  PORC-UPDATED-TS            PIC X(26).
           05  PORC-CREATED-TS            PIC X(26).
           05  PORC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORC-FILLER          PIC X(30).
