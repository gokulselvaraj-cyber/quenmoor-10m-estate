      * ==================================================================
      * COPYBOOK : PORT008Q - TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT008Q.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(16).
           05  PORT-CARGO-CLASS           PIC X(4).
           05  PORT-CURRENCY-CODE         PIC X(3).
           05  PORT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORT-QUANTITY              PIC S9(9) COMP.
           05  PORT-PRIORITY              PIC S9(9) COMP.
           05  PORT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORT-APPROVED-FLAG         PIC X.
           05  PORT-FILLER          PIC X(18).
