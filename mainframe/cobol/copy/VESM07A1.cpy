      * ==================================================================
      * COPYBOOK : VESM07A1 - IBERIA1MARINE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESM07A1.
           05  VESM-REC-TYPE        PIC X(2).
           05  VESM-VESSEL-NO             PIC X(12).
           05  VESM-MARINE-REF            PIC X(10).
           05  VESM-SETTLEMENT-DATE       PIC 9(8).
           05  VESM-SETTLEMENT-DATE-R REDEFINES VESM-SETTLEMENT-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESM-EFFECTIVE-DATE        PIC 9(8).
           05  VESM-EFFECTIVE-DATE-R REDEFINES VESM-EFFECTIVE-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-EXPIRY-DATE           PIC 9(8).
           05  VESM-EXPIRY-DATE-R REDEFINES VESM-EXPIRY-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-COUNTRY-CODE          PIC X(2).
           05  VESM-APPROVED-FLAG         PIC X.
           05  VESM-LINE-COUNT            PIC S9(9) COMP.
           05  VESM-PORT-OF-LOADING       PIC X(5).
           05  VESM-REMARKS               PIC X(120).
           05  VESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESM-QUANTITY              PIC S9(9) COMP.
           05  VESM-FILLER          PIC X(17).
