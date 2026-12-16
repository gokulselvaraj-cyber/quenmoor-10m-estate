      * ==================================================================
      * COPYBOOK : CARR078W - IBERIA1REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR078W.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(16).
           05  CARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARR-PORT-OF-LOADING       PIC X(5).
           05  CARR-CREATED-TS            PIC X(26).
           05  CARR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARR-TREATY-REF            PIC X(12).
           05  CARR-PERIL-CODE            PIC X(4).
           05  CARR-FILLER          PIC X(24).
