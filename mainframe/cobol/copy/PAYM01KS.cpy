      * ==================================================================
      * COPYBOOK : PAYM01KS - APAC MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM01KS.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(10).
           05  PAYM-TREATY-REF            PIC X(12).
           05  PAYM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYM-UPDATED-TS            PIC X(26).
           05  PAYM-CREATED-TS            PIC X(26).
           05  PAYM-CARGO-CLASS           PIC X(4).
           05  PAYM-INSURED-NAME          PIC X(60).
           05  PAYM-VOYAGE-REF            PIC X(16).
           05  PAYM-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYM-QUANTITY              PIC S9(9) COMP.
           05  PAYM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYM-FILLER          PIC X(20).
