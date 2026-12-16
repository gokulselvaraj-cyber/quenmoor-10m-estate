      * ==================================================================
      * COPYBOOK : CARR05KW - APAC1REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR05KW.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(10).
           05  CARR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARR-TREATY-REF            PIC X(12).
           05  CARR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARR-CREATED-BY            PIC X(12).
           05  CARR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARR-CURRENCY-CODE         PIC X(3).
           05  CARR-PORT-OF-DISCHARGE     PIC X(5).
           05  CARR-CREATED-TS            PIC X(26).
           05  CARR-CARGO-CLASS           PIC X(4).
           05  CARR-UPDATED-TS            PIC X(26).
           05  CARR-FILLER          PIC X(24).
