      * ==================================================================
      * COPYBOOK : INVO085F - GULF1OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO085F.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(12).
           05  INVO-CREATED-BY            PIC X(12).
           05  INVO-LIEN-FLAG             PIC X.
           05  INVO-PERIL-CODE            PIC X(4).
           05  INVO-PORT-OF-DISCHARGE     PIC X(5).
           05  INVO-PRIORITY              PIC S9(9) COMP.
           05  INVO-REMARKS               PIC X(120).
           05  INVO-CANCELLED-FLAG        PIC X.
           05  INVO-CREATED-TS            PIC X(26).
           05  INVO-QUANTITY              PIC S9(9) COMP.
           05  INVO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVO-BROKER-REF            PIC X(14).
           05  INVO-COUNTRY-CODE          PIC X(2).
           05  INVO-FILLER          PIC X(19).
