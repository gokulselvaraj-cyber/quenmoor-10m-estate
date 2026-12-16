      * ==================================================================
      * COPYBOOK : DOCR02M0 - NORDIC REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR02M0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(10).
           05  DOCR-VESSEL-NAME           PIC X(40).
           05  DOCR-VOYAGE-REF            PIC X(16).
           05  DOCR-SURVEYOR-REF          PIC X(12).
           05  DOCR-UPDATED-TS            PIC X(26).
           05  DOCR-CREATED-TS            PIC X(26).
           05  DOCR-EXPIRY-DATE           PIC 9(8).
           05  DOCR-EXPIRY-DATE-R REDEFINES DOCR-EXPIRY-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-TREATY-REF            PIC X(12).
           05  DOCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCR-APPROVED-FLAG         PIC X.
           05  DOCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCR-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCR-FILLER          PIC X(16).
