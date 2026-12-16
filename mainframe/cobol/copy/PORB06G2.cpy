      * ==================================================================
      * COPYBOOK : PORB06G2 - AMER1BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB06G2.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(12).
           05  PORB-PORT-OF-LOADING       PIC X(5).
           05  PORB-QUANTITY              PIC S9(9) COMP.
           05  PORB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORB-STATUS-CODE           PIC X(3).
           05  PORB-CREATED-BY            PIC X(12).
           05  PORB-PERIL-CODE            PIC X(4).
           05  PORB-PORT-OF-DISCHARGE     PIC X(5).
           05  PORB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-CARGO-CLASS           PIC X(4).
           05  PORB-CREATED-TS            PIC X(26).
           05  PORB-FILLER          PIC X(18).
