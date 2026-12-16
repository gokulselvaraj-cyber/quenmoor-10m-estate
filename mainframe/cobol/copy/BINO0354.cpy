      * ==================================================================
      * COPYBOOK : BINO0354 - IBERIA OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO0354.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(10).
           05  BINO-APPROVED-FLAG         PIC X.
           05  BINO-CANCELLED-FLAG        PIC X.
           05  BINO-CREATED-BY            PIC X(12).
           05  BINO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINO-PORT-OF-LOADING       PIC X(5).
           05  BINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINO-SETTLEMENT-DATE       PIC 9(8).
           05  BINO-SETTLEMENT-DATE-R REDEFINES BINO-SETTLEMENT-DATE.
               10  BINO-YYYY  PIC 9(4).
               10  BINO-MM    PIC 99.
               10  BINO-DD    PIC 99.
           05  BINO-CREATED-TS            PIC X(26).
           05  BINO-FILLER          PIC X(32).
