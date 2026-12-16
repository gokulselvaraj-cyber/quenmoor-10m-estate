      * ==================================================================
      * COPYBOOK : DOCR0360 - IBERIA REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR0360.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(16).
           05  DOCR-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCR-VOYAGE-REF            PIC X(16).
           05  DOCR-BROKER-REF            PIC X(14).
           05  DOCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCR-CANCELLED-FLAG        PIC X.
           05  DOCR-SURVEYOR-REF          PIC X(12).
           05  DOCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCR-EXPIRY-DATE           PIC 9(8).
           05  DOCR-EXPIRY-DATE-R REDEFINES DOCR-EXPIRY-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-PORT-OF-LOADING       PIC X(5).
           05  DOCR-CARGO-CLASS           PIC X(4).
           05  DOCR-FILLER          PIC X(16).
