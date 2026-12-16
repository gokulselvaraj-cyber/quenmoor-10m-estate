      * ==================================================================
      * COPYBOOK : DEDS0237 - AMER STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS0237.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(12).
           05  DEDS-APPROVED-FLAG         PIC X.
           05  DEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDS-EXPIRY-DATE           PIC 9(8).
           05  DEDS-EXPIRY-DATE-R REDEFINES DEDS-EXPIRY-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-CREATED-BY            PIC X(12).
           05  DEDS-PERIL-CODE            PIC X(4).
           05  DEDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDS-COUNTRY-CODE          PIC X(2).
           05  DEDS-VOYAGE-REF            PIC X(16).
           05  DEDS-INSURED-NAME          PIC X(60).
           05  DEDS-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDS-CREATED-TS            PIC X(26).
           05  DEDS-FILLER          PIC X(35).
