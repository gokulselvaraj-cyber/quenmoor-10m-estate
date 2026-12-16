      * ==================================================================
      * COPYBOOK : CANL0016 - LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL0016.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(12).
           05  CANL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANL-SETTLEMENT-DATE       PIC 9(8).
           05  CANL-SETTLEMENT-DATE-R REDEFINES CANL-SETTLEMENT-DATE.
               10  CANL-YYYY  PIC 9(4).
               10  CANL-MM    PIC 99.
               10  CANL-DD    PIC 99.
           05  CANL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANL-QUANTITY              PIC S9(9) COMP.
           05  CANL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANL-PERIL-CODE            PIC X(4).
           05  CANL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANL-REMARKS               PIC X(120).
           05  CANL-FILLER          PIC X(34).
