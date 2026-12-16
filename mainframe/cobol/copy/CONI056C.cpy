      * ==================================================================
      * COPYBOOK : CONI056C - EMEA1INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI056C.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(10).
           05  CONI-CREATED-TS            PIC X(26).
           05  CONI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONI-SETTLEMENT-DATE       PIC 9(8).
           05  CONI-SETTLEMENT-DATE-R REDEFINES CONI-SETTLEMENT-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-PORT-OF-DISCHARGE     PIC X(5).
           05  CONI-QUANTITY              PIC S9(9) COMP.
           05  CONI-CREATED-BY            PIC X(12).
           05  CONI-VESSEL-NAME           PIC X(40).
           05  CONI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONI-REMARKS               PIC X(120).
           05  CONI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONI-FILLER          PIC X(28).
