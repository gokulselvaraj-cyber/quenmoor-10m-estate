      * ==================================================================
      * COPYBOOK : DOCR03Q0 - GULF REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR03Q0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(16).
           05  DOCR-BROKER-REF            PIC X(14).
           05  DOCR-INSURED-NAME          PIC X(60).
           05  DOCR-UPDATED-TS            PIC X(26).
           05  DOCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCR-CARGO-CLASS           PIC X(4).
           05  DOCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCR-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCR-LIEN-FLAG             PIC X.
           05  DOCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCR-FILLER          PIC X(16).
