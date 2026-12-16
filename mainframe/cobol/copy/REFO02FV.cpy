      * ==================================================================
      * COPYBOOK : REFO02FV - NORDIC OFFSHORE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFO02FV.
           05  REFO-REC-TYPE        PIC X(2).
           05  REFO-REFERRAL-NO           PIC X(12).
           05  REFO-OFFSHORE-REF          PIC X(10).
           05  REFO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFO-EXPIRY-DATE           PIC 9(8).
           05  REFO-EXPIRY-DATE-R REDEFINES REFO-EXPIRY-DATE.
               10  REFO-YYYY  PIC 9(4).
               10  REFO-MM    PIC 99.
               10  REFO-DD    PIC 99.
           05  REFO-CREATED-BY            PIC X(12).
           05  REFO-VOYAGE-REF            PIC X(16).
           05  REFO-REMARKS               PIC X(120).
           05  REFO-APPROVED-FLAG         PIC X.
           05  REFO-CREATED-TS            PIC X(26).
           05  REFO-SETTLEMENT-DATE       PIC 9(8).
           05  REFO-SETTLEMENT-DATE-R REDEFINES REFO-SETTLEMENT-DATE.
               10  REFO-YYYY  PIC 9(4).
               10  REFO-MM    PIC 99.
               10  REFO-DD    PIC 99.
           05  REFO-CURRENCY-CODE         PIC X(3).
           05  REFO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFO-FILLER          PIC X(35).
