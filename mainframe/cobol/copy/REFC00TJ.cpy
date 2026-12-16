      * ==================================================================
      * COPYBOOK : REFC00TJ - EMEA CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC00TJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(16).
           05  REFC-APPROVED-FLAG         PIC X.
           05  REFC-UPDATED-TS            PIC X(26).
           05  REFC-SETTLEMENT-DATE       PIC 9(8).
           05  REFC-SETTLEMENT-DATE-R REDEFINES REFC-SETTLEMENT-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-PORT-OF-LOADING       PIC X(5).
           05  REFC-CREATED-TS            PIC X(26).
           05  REFC-EXPIRY-DATE           PIC 9(8).
           05  REFC-EXPIRY-DATE-R REDEFINES REFC-EXPIRY-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-CURRENCY-CODE         PIC X(3).
           05  REFC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFC-FILLER          PIC X(23).
