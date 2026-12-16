      * ==================================================================
      * COPYBOOK : REFM05CV - EMEA1MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM05CV.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(10).
           05  REFM-CREATED-BY            PIC X(12).
           05  REFM-REMARKS               PIC X(120).
           05  REFM-QUANTITY              PIC S9(9) COMP.
           05  REFM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFM-VESSEL-NAME           PIC X(40).
           05  REFM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFM-CREATED-TS            PIC X(26).
           05  REFM-INSURED-NAME          PIC X(60).
           05  REFM-EFFECTIVE-DATE        PIC 9(8).
           05  REFM-EFFECTIVE-DATE-R REDEFINES REFM-EFFECTIVE-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-PORT-OF-DISCHARGE     PIC X(5).
           05  REFM-UPDATED-TS            PIC X(26).
           05  REFM-SETTLEMENT-DATE       PIC 9(8).
           05  REFM-SETTLEMENT-DATE-R REDEFINES REFM-SETTLEMENT-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-FILLER          PIC X(23).
