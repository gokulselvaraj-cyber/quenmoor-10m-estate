      * ==================================================================
      * COPYBOOK : DOCR04U0 - LEVANT REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR04U0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(12).
           05  DOCR-CANCELLED-FLAG        PIC X.
           05  DOCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCR-TREATY-REF            PIC X(12).
           05  DOCR-COUNTRY-CODE          PIC X(2).
           05  DOCR-CONTACT-EMAIL         PIC X(80).
           05  DOCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCR-SETTLEMENT-DATE       PIC 9(8).
           05  DOCR-SETTLEMENT-DATE-R REDEFINES DOCR-SETTLEMENT-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-CURRENCY-CODE         PIC X(3).
           05  DOCR-FILLER          PIC X(16).
