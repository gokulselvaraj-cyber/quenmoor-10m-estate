      * ==================================================================
      * COPYBOOK : QUOR06E2 - AMER1REINSURANCE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOR06E2.
           05  QUOR-REC-TYPE        PIC X(2).
           05  QUOR-QUOTE-NO              PIC X(12).
           05  QUOR-REINSURANCE-REF       PIC X(12).
           05  QUOR-VESSEL-NAME           PIC X(40).
           05  QUOR-QUANTITY              PIC S9(9) COMP.
           05  QUOR-CARGO-CLASS           PIC X(4).
           05  QUOR-LIEN-FLAG             PIC X.
           05  QUOR-VOYAGE-REF            PIC X(16).
           05  QUOR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOR-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOR-PRIORITY              PIC S9(9) COMP.
           05  QUOR-FILLER          PIC X(18).
