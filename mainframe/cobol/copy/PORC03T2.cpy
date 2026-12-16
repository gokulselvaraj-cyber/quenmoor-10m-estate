      * ==================================================================
      * COPYBOOK : PORC03T2 - GULF CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC03T2.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(12).
           05  PORC-QUANTITY              PIC S9(9) COMP.
           05  PORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORC-STATUS-CODE           PIC X(3).
           05  PORC-BROKER-REF            PIC X(14).
           05  PORC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORC-CREATED-TS            PIC X(26).
           05  PORC-COUNTRY-CODE          PIC X(2).
           05  PORC-CURRENCY-CODE         PIC X(3).
           05  PORC-REMARKS               PIC X(120).
           05  PORC-PRIORITY              PIC S9(9) COMP.
           05  PORC-CANCELLED-FLAG        PIC X.
           05  PORC-FILLER          PIC X(30).
