      * ==================================================================
      * COPYBOOK : PAYL07BG - IBERIA1LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL07BG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(10).
           05  PAYL-CANCELLED-FLAG        PIC X.
           05  PAYL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-APPROVED-FLAG         PIC X.
           05  PAYL-UPDATED-TS            PIC X(26).
           05  PAYL-VOYAGE-REF            PIC X(16).
           05  PAYL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-CREATED-TS            PIC X(26).
           05  PAYL-REMARKS               PIC X(120).
           05  PAYL-CARGO-CLASS           PIC X(4).
           05  PAYL-QUANTITY              PIC S9(9) COMP.
           05  PAYL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYL-FILLER          PIC X(20).
