      * ==================================================================
      * COPYBOOK : DEPR0639 - APAC1REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR0639.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(12).
           05  DEPR-UPDATED-TS            PIC X(26).
           05  DEPR-EFFECTIVE-DATE        PIC 9(8).
           05  DEPR-EFFECTIVE-DATE-R REDEFINES DEPR-EFFECTIVE-DATE.
               10  DEPR-YYYY  PIC 9(4).
               10  DEPR-MM    PIC 99.
               10  DEPR-DD    PIC 99.
           05  DEPR-VESSEL-NAME           PIC X(40).
           05  DEPR-REMARKS               PIC X(120).
           05  DEPR-BROKER-REF            PIC X(14).
           05  DEPR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPR-CANCELLED-FLAG        PIC X.
           05  DEPR-APPROVED-FLAG         PIC X.
           05  DEPR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPR-PERIL-CODE            PIC X(4).
           05  DEPR-FILLER          PIC X(37).
