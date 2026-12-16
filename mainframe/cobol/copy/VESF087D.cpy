      * ==================================================================
      * COPYBOOK : VESF087D - GULF1FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF087D.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(12).
           05  VESF-COUNTRY-CODE          PIC X(2).
           05  VESF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESF-INSURED-NAME          PIC X(60).
           05  VESF-EFFECTIVE-DATE        PIC 9(8).
           05  VESF-EFFECTIVE-DATE-R REDEFINES VESF-EFFECTIVE-DATE.
               10  VESF-YYYY  PIC 9(4).
               10  VESF-MM    PIC 99.
               10  VESF-DD    PIC 99.
           05  VESF-CANCELLED-FLAG        PIC X.
           05  VESF-CURRENCY-CODE         PIC X(3).
           05  VESF-CREATED-TS            PIC X(26).
           05  VESF-EXPIRY-DATE           PIC 9(8).
           05  VESF-EXPIRY-DATE-R REDEFINES VESF-EXPIRY-DATE.
               10  VESF-YYYY  PIC 9(4).
               10  VESF-MM    PIC 99.
               10  VESF-DD    PIC 99.
           05  VESF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESF-LIEN-FLAG             PIC X.
           05  VESF-SETTLEMENT-DATE       PIC 9(8).
           05  VESF-SETTLEMENT-DATE-R REDEFINES VESF-SETTLEMENT-DATE.
               10  VESF-YYYY  PIC 9(4).
               10  VESF-MM    PIC 99.
               10  VESF-DD    PIC 99.
           05  VESF-FILLER          PIC X(17).
