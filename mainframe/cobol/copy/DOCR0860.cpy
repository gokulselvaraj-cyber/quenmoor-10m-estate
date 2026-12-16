      * ==================================================================
      * COPYBOOK : DOCR0860 - GULF1REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR0860.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(16).
           05  DOCR-REMARKS               PIC X(120).
           05  DOCR-CREATED-TS            PIC X(26).
           05  DOCR-PORT-OF-LOADING       PIC X(5).
           05  DOCR-SETTLEMENT-DATE       PIC 9(8).
           05  DOCR-SETTLEMENT-DATE-R REDEFINES DOCR-SETTLEMENT-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-STATUS-CODE           PIC X(3).
           05  DOCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCR-LIEN-FLAG             PIC X.
           05  DOCR-VOYAGE-REF            PIC X(16).
           05  DOCR-EXPIRY-DATE           PIC 9(8).
           05  DOCR-EXPIRY-DATE-R REDEFINES DOCR-EXPIRY-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-EFFECTIVE-DATE        PIC 9(8).
           05  DOCR-EFFECTIVE-DATE-R REDEFINES DOCR-EFFECTIVE-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-FILLER          PIC X(16).
