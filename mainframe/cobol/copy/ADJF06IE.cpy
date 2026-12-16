      * ==================================================================
      * COPYBOOK : ADJF06IE - AMER1FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF06IE.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(16).
           05  ADJF-REMARKS               PIC X(120).
           05  ADJF-CARGO-CLASS           PIC X(4).
           05  ADJF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJF-SETTLEMENT-DATE       PIC 9(8).
           05  ADJF-SETTLEMENT-DATE-R REDEFINES ADJF-SETTLEMENT-DATE.
               10  ADJF-YYYY  PIC 9(4).
               10  ADJF-MM    PIC 99.
               10  ADJF-DD    PIC 99.
           05  ADJF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJF-CREATED-TS            PIC X(26).
           05  ADJF-CANCELLED-FLAG        PIC X.
           05  ADJF-FILLER          PIC X(30).
