      * ==================================================================
      * COPYBOOK : DOCR07M0 - IBERIA1REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR07M0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(10).
           05  DOCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCR-QUANTITY              PIC S9(9) COMP.
           05  DOCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCR-CONTACT-EMAIL         PIC X(80).
           05  DOCR-VESSEL-NAME           PIC X(40).
           05  DOCR-COUNTRY-CODE          PIC X(2).
           05  DOCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCR-FILLER          PIC X(16).
