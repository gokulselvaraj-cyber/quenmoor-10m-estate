      * ==================================================================
      * COPYBOOK : BINR05S4 - APAC1REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR05S4.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(16).
           05  BINR-LIEN-FLAG             PIC X.
           05  BINR-INSURED-NAME          PIC X(60).
           05  BINR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINR-CREATED-TS            PIC X(26).
           05  BINR-CREATED-BY            PIC X(12).
           05  BINR-VOYAGE-REF            PIC X(16).
           05  BINR-APPROVED-FLAG         PIC X.
           05  BINR-COUNTRY-CODE          PIC X(2).
           05  BINR-STATUS-CODE           PIC X(3).
           05  BINR-CURRENCY-CODE         PIC X(3).
           05  BINR-EXPIRY-DATE           PIC 9(8).
           05  BINR-EXPIRY-DATE-R REDEFINES BINR-EXPIRY-DATE.
               10  BINR-YYYY  PIC 9(4).
               10  BINR-MM    PIC 99.
               10  BINR-DD    PIC 99.
           05  BINR-FILLER          PIC X(20).
