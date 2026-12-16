      * ==================================================================
      * COPYBOOK : DOCO05J0 - EMEA1OFFSHORE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCO05J0.
           05  DOCO-REC-TYPE        PIC X(2).
           05  DOCO-DOCUMENT-NO           PIC X(12).
           05  DOCO-OFFSHORE-REF          PIC X(16).
           05  DOCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCO-CREATED-TS            PIC X(26).
           05  DOCO-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCO-STATUS-CODE           PIC X(3).
           05  DOCO-COUNTRY-CODE          PIC X(2).
           05  DOCO-UPDATED-TS            PIC X(26).
           05  DOCO-PRIORITY              PIC S9(9) COMP.
           05  DOCO-BROKER-REF            PIC X(14).
           05  DOCO-FILLER          PIC X(28).
