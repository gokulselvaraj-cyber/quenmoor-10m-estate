      * ==================================================================
      * COPYBOOK : SETR01DF - APAC REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR01DF.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(16).
           05  SETR-EXPIRY-DATE           PIC 9(8).
           05  SETR-EXPIRY-DATE-R REDEFINES SETR-EXPIRY-DATE.
               10  SETR-YYYY  PIC 9(4).
               10  SETR-MM    PIC 99.
               10  SETR-DD    PIC 99.
           05  SETR-INSURED-NAME          PIC X(60).
           05  SETR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETR-CANCELLED-FLAG        PIC X.
           05  SETR-VOYAGE-REF            PIC X(16).
           05  SETR-CURRENCY-CODE         PIC X(3).
           05  SETR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETR-COUNTRY-CODE          PIC X(2).
           05  SETR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETR-VESSEL-NAME           PIC X(40).
           05  SETR-SETTLEMENT-DATE       PIC 9(8).
           05  SETR-SETTLEMENT-DATE-R REDEFINES SETR-SETTLEMENT-DATE.
               10  SETR-YYYY  PIC 9(4).
               10  SETR-MM    PIC 99.
               10  SETR-DD    PIC 99.
           05  SETR-REMARKS               PIC X(120).
           05  SETR-FILLER          PIC X(19).
