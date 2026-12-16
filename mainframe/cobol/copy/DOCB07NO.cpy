      * ==================================================================
      * COPYBOOK : DOCB07NO - IBERIA1BROKER DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCB07NO.
           05  DOCB-REC-TYPE        PIC X(2).
           05  DOCB-DOCUMENT-NO           PIC X(12).
           05  DOCB-BROKER-REF            PIC X(16).
           05  DOCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCB-CREATED-TS            PIC X(26).
           05  DOCB-COUNTRY-CODE          PIC X(2).
           05  DOCB-VESSEL-NAME           PIC X(40).
           05  DOCB-REMARKS               PIC X(120).
           05  DOCB-VOYAGE-REF            PIC X(16).
           05  DOCB-CARGO-CLASS           PIC X(4).
           05  DOCB-FILLER          PIC X(28).
