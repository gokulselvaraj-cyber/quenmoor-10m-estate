      * ==================================================================
      * COPYBOOK : DOCR0720 - NORDIC1REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR0720.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(10).
           05  DOCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCR-PRIORITY              PIC S9(9) COMP.
           05  DOCR-SETTLEMENT-DATE       PIC 9(8).
           05  DOCR-SETTLEMENT-DATE-R REDEFINES DOCR-SETTLEMENT-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCR-APPROVED-FLAG         PIC X.
           05  DOCR-CREATED-BY            PIC X(12).
           05  DOCR-CREATED-TS            PIC X(26).
           05  DOCR-INSURED-NAME          PIC X(60).
           05  DOCR-SURVEYOR-REF          PIC X(12).
           05  DOCR-FILLER          PIC X(16).
