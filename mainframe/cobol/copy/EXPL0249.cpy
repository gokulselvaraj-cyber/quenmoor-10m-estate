      * ==================================================================
      * COPYBOOK : EXPL0249 - AMER LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL0249.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(12).
           05  EXPL-INSURED-NAME          PIC X(60).
           05  EXPL-VESSEL-NAME           PIC X(40).
           05  EXPL-CREATED-BY            PIC X(12).
           05  EXPL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPL-CARGO-CLASS           PIC X(4).
           05  EXPL-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPL-UPDATED-TS            PIC X(26).
           05  EXPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPL-STATUS-CODE           PIC X(3).
           05  EXPL-CANCELLED-FLAG        PIC X.
           05  EXPL-SETTLEMENT-DATE       PIC 9(8).
           05  EXPL-SETTLEMENT-DATE-R REDEFINES EXPL-SETTLEMENT-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-FILLER          PIC X(25).
