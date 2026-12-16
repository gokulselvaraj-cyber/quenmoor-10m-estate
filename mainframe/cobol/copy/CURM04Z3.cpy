      * ==================================================================
      * COPYBOOK : CURM04Z3 - LEVANT MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM04Z3.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(12).
           05  CURM-APPROVED-FLAG         PIC X.
           05  CURM-QUANTITY              PIC S9(9) COMP.
           05  CURM-PORT-OF-LOADING       PIC X(5).
           05  CURM-CANCELLED-FLAG        PIC X.
           05  CURM-EXPIRY-DATE           PIC 9(8).
           05  CURM-EXPIRY-DATE-R REDEFINES CURM-EXPIRY-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-INSURED-NAME          PIC X(60).
           05  CURM-REMARKS               PIC X(120).
           05  CURM-BROKER-REF            PIC X(14).
           05  CURM-VESSEL-NAME           PIC X(40).
           05  CURM-SETTLEMENT-DATE       PIC 9(8).
           05  CURM-SETTLEMENT-DATE-R REDEFINES CURM-SETTLEMENT-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-FILLER          PIC X(31).
