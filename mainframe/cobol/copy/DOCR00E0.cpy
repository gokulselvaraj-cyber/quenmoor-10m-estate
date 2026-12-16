      * ==================================================================
      * COPYBOOK : DOCR00E0 - REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR00E0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(10).
           05  DOCR-BROKER-REF            PIC X(14).
           05  DOCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCR-TREATY-REF            PIC X(12).
           05  DOCR-CURRENCY-CODE         PIC X(3).
           05  DOCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCR-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCR-CONTACT-EMAIL         PIC X(80).
           05  DOCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCR-STATUS-CODE           PIC X(3).
           05  DOCR-PERIL-CODE            PIC X(4).
           05  DOCR-EXPIRY-DATE           PIC 9(8).
           05  DOCR-EXPIRY-DATE-R REDEFINES DOCR-EXPIRY-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-FILLER          PIC X(16).
