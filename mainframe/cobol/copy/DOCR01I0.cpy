      * ==================================================================
      * COPYBOOK : DOCR01I0 - APAC REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR01I0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(12).
           05  DOCR-EXPIRY-DATE           PIC 9(8).
           05  DOCR-EXPIRY-DATE-R REDEFINES DOCR-EXPIRY-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-VESSEL-NAME           PIC X(40).
           05  DOCR-TREATY-REF            PIC X(12).
           05  DOCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCR-LIEN-FLAG             PIC X.
           05  DOCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCR-CREATED-BY            PIC X(12).
           05  DOCR-FILLER          PIC X(16).
