      * ==================================================================
      * COPYBOOK : DOCB03RO - GULF BROKER DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCB03RO.
           05  DOCB-REC-TYPE        PIC X(2).
           05  DOCB-DOCUMENT-NO           PIC X(12).
           05  DOCB-BROKER-REF            PIC X(10).
           05  DOCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCB-CURRENCY-CODE         PIC X(3).
           05  DOCB-CANCELLED-FLAG        PIC X.
           05  DOCB-CARGO-CLASS           PIC X(4).
           05  DOCB-INSURED-NAME          PIC X(60).
           05  DOCB-VOYAGE-REF            PIC X(16).
           05  DOCB-CONTACT-EMAIL         PIC X(80).
           05  DOCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCB-REMARKS               PIC X(120).
           05  DOCB-FILLER          PIC X(28).
