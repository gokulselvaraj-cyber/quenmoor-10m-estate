      * ==================================================================
      * COPYBOOK : COVI00F6 - INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI00F6.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(12).
           05  COVI-EXPIRY-DATE           PIC 9(8).
           05  COVI-EXPIRY-DATE-R REDEFINES COVI-EXPIRY-DATE.
               10  COVI-YYYY  PIC 9(4).
               10  COVI-MM    PIC 99.
               10  COVI-DD    PIC 99.
           05  COVI-SETTLEMENT-DATE       PIC 9(8).
           05  COVI-SETTLEMENT-DATE-R REDEFINES COVI-SETTLEMENT-DATE.
               10  COVI-YYYY  PIC 9(4).
               10  COVI-MM    PIC 99.
               10  COVI-DD    PIC 99.
           05  COVI-UPDATED-TS            PIC X(26).
           05  COVI-CREATED-BY            PIC X(12).
           05  COVI-PERIL-CODE            PIC X(4).
           05  COVI-APPROVED-FLAG         PIC X.
           05  COVI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVI-PRIORITY              PIC S9(9) COMP.
           05  COVI-INSURED-NAME          PIC X(60).
           05  COVI-VESSEL-NAME           PIC X(40).
           05  COVI-FILLER          PIC X(34).
