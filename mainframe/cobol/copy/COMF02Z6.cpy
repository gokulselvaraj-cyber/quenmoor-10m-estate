      * ==================================================================
      * COPYBOOK : COMF02Z6 - IBERIA FLEET COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMF02Z6.
           05  COMF-REC-TYPE        PIC X(2).
           05  COMF-COMMISSION-NO         PIC X(12).
           05  COMF-FLEET-REF             PIC X(16).
           05  COMF-SETTLEMENT-DATE       PIC 9(8).
           05  COMF-SETTLEMENT-DATE-R REDEFINES COMF-SETTLEMENT-DATE.
               10  COMF-YYYY  PIC 9(4).
               10  COMF-MM    PIC 99.
               10  COMF-DD    PIC 99.
           05  COMF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMF-PORT-OF-DISCHARGE     PIC X(5).
           05  COMF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMF-EFFECTIVE-DATE        PIC 9(8).
           05  COMF-EFFECTIVE-DATE-R REDEFINES COMF-EFFECTIVE-DATE.
               10  COMF-YYYY  PIC 9(4).
               10  COMF-MM    PIC 99.
               10  COMF-DD    PIC 99.
           05  COMF-VOYAGE-REF            PIC X(16).
           05  COMF-INSURED-NAME          PIC X(60).
           05  COMF-CARGO-CLASS           PIC X(4).
           05  COMF-PORT-OF-LOADING       PIC X(5).
           05  COMF-CANCELLED-FLAG        PIC X.
           05  COMF-EXPIRY-DATE           PIC 9(8).
           05  COMF-EXPIRY-DATE-R REDEFINES COMF-EXPIRY-DATE.
               10  COMF-YYYY  PIC 9(4).
               10  COMF-MM    PIC 99.
               10  COMF-DD    PIC 99.
           05  COMF-CREATED-TS            PIC X(26).
           05  COMF-FILLER          PIC X(34).
