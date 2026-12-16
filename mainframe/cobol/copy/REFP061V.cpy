      * ==================================================================
      * COPYBOOK : REFP061V - APAC1PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP061V.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(10).
           05  REFP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFP-CREATED-TS            PIC X(26).
           05  REFP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFP-PERIL-CODE            PIC X(4).
           05  REFP-CURRENCY-CODE         PIC X(3).
           05  REFP-TREATY-REF            PIC X(12).
           05  REFP-SETTLEMENT-DATE       PIC 9(8).
           05  REFP-SETTLEMENT-DATE-R REDEFINES REFP-SETTLEMENT-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-EXPIRY-DATE           PIC 9(8).
           05  REFP-EXPIRY-DATE-R REDEFINES REFP-EXPIRY-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-PORT-OF-DISCHARGE     PIC X(5).
           05  REFP-APPROVED-FLAG         PIC X.
           05  REFP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFP-FILLER          PIC X(35).
