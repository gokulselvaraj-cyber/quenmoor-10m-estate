      * ==================================================================
      * COPYBOOK : INVO06HF - AMER1OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO06HF.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(16).
           05  INVO-CARGO-CLASS           PIC X(4).
           05  INVO-COUNTRY-CODE          PIC X(2).
           05  INVO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVO-PERIL-CODE            PIC X(4).
           05  INVO-VOYAGE-REF            PIC X(16).
           05  INVO-QUANTITY              PIC S9(9) COMP.
           05  INVO-PRIORITY              PIC S9(9) COMP.
           05  INVO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVO-INSURED-NAME          PIC X(60).
           05  INVO-LINE-COUNT            PIC S9(9) COMP.
           05  INVO-PORT-OF-DISCHARGE     PIC X(5).
           05  INVO-FILLER          PIC X(19).
