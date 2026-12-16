      * ==================================================================
      * COPYBOOK : INVO02LF - NORDIC OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO02LF.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(10).
           05  INVO-COUNTRY-CODE          PIC X(2).
           05  INVO-PORT-OF-DISCHARGE     PIC X(5).
           05  INVO-PERIL-CODE            PIC X(4).
           05  INVO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVO-PRIORITY              PIC S9(9) COMP.
           05  INVO-CURRENCY-CODE         PIC X(3).
           05  INVO-BROKER-REF            PIC X(14).
           05  INVO-REMARKS               PIC X(120).
           05  INVO-FILLER          PIC X(19).
