      * ==================================================================
      * COPYBOOK : STAR07RX - IBERIA1REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR07RX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(10).
           05  STAR-TREATY-REF            PIC X(12).
           05  STAR-APPROVED-FLAG         PIC X.
           05  STAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAR-EXPIRY-DATE           PIC 9(8).
           05  STAR-EXPIRY-DATE-R REDEFINES STAR-EXPIRY-DATE.
               10  STAR-YYYY  PIC 9(4).
               10  STAR-MM    PIC 99.
               10  STAR-DD    PIC 99.
           05  STAR-PERIL-CODE            PIC X(4).
           05  STAR-UPDATED-TS            PIC X(26).
           05  STAR-REMARKS               PIC X(120).
           05  STAR-VOYAGE-REF            PIC X(16).
           05  STAR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAR-EFFECTIVE-DATE        PIC 9(8).
           05  STAR-EFFECTIVE-DATE-R REDEFINES STAR-EFFECTIVE-DATE.
               10  STAR-YYYY  PIC 9(4).
               10  STAR-MM    PIC 99.
               10  STAR-DD    PIC 99.
           05  STAR-SETTLEMENT-DATE       PIC 9(8).
           05  STAR-SETTLEMENT-DATE-R REDEFINES STAR-SETTLEMENT-DATE.
               10  STAR-YYYY  PIC 9(4).
               10  STAR-MM    PIC 99.
               10  STAR-DD    PIC 99.
           05  STAR-COUNTRY-CODE          PIC X(2).
           05  STAR-FILLER          PIC X(37).
