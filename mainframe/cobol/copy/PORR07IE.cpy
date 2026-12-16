      * ==================================================================
      * COPYBOOK : PORR07IE - IBERIA1REINSURANCE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORR07IE.
           05  PORR-REC-TYPE        PIC X(2).
           05  PORR-PORT-NO               PIC X(12).
           05  PORR-REINSURANCE-REF       PIC X(16).
           05  PORR-CANCELLED-FLAG        PIC X.
           05  PORR-CREATED-BY            PIC X(12).
           05  PORR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORR-BROKER-REF            PIC X(14).
           05  PORR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORR-FILLER          PIC X(30).
