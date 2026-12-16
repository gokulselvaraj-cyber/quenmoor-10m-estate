      * ==================================================================
      * COPYBOOK : CURM08B3 - GULF1MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM08B3.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(12).
           05  CURM-CARGO-CLASS           PIC X(4).
           05  CURM-INSURED-NAME          PIC X(60).
           05  CURM-SURVEYOR-REF          PIC X(12).
           05  CURM-CREATED-BY            PIC X(12).
           05  CURM-VESSEL-NAME           PIC X(40).
           05  CURM-SETTLEMENT-DATE       PIC 9(8).
           05  CURM-SETTLEMENT-DATE-R REDEFINES CURM-SETTLEMENT-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-COUNTRY-CODE          PIC X(2).
           05  CURM-BROKER-REF            PIC X(14).
           05  CURM-REMARKS               PIC X(120).
           05  CURM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURM-APPROVED-FLAG         PIC X.
           05  CURM-EXPIRY-DATE           PIC 9(8).
           05  CURM-EXPIRY-DATE-R REDEFINES CURM-EXPIRY-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-FILLER          PIC X(31).
