      * ==================================================================
      * COPYBOOK : VESM00M1 - EMEA MARINE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESM00M1.
           05  VESM-REC-TYPE        PIC X(2).
           05  VESM-VESSEL-NO             PIC X(12).
           05  VESM-MARINE-REF            PIC X(16).
           05  VESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESM-CARGO-CLASS           PIC X(4).
           05  VESM-CREATED-TS            PIC X(26).
           05  VESM-LIEN-FLAG             PIC X.
           05  VESM-EXPIRY-DATE           PIC 9(8).
           05  VESM-EXPIRY-DATE-R REDEFINES VESM-EXPIRY-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-CANCELLED-FLAG        PIC X.
           05  VESM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESM-SETTLEMENT-DATE       PIC 9(8).
           05  VESM-SETTLEMENT-DATE-R REDEFINES VESM-SETTLEMENT-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-CREATED-BY            PIC X(12).
           05  VESM-APPROVED-FLAG         PIC X.
           05  VESM-FILLER          PIC X(17).
