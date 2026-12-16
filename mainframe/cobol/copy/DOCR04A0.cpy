      * ==================================================================
      * COPYBOOK : DOCR04A0 - BALTIC REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR04A0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(10).
           05  DOCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCR-CREATED-TS            PIC X(26).
           05  DOCR-CONTACT-EMAIL         PIC X(80).
           05  DOCR-SURVEYOR-REF          PIC X(12).
           05  DOCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCR-LINE-COUNT            PIC S9(9) COMP.
           05  DOCR-COUNTRY-CODE          PIC X(2).
           05  DOCR-CANCELLED-FLAG        PIC X.
           05  DOCR-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCR-FILLER          PIC X(16).
