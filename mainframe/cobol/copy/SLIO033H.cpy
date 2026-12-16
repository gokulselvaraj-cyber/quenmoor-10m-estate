      * ==================================================================
      * COPYBOOK : SLIO033H - IBERIA OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO033H.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(10).
           05  SLIO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIO-CARGO-CLASS           PIC X(4).
           05  SLIO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIO-VOYAGE-REF            PIC X(16).
           05  SLIO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIO-PORT-OF-LOADING       PIC X(5).
           05  SLIO-FILLER          PIC X(21).
