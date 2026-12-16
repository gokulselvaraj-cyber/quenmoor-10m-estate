      * ==================================================================
      * COPYBOOK : PAYP01PS - AMER PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP01PS.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(10).
           05  PAYP-QUANTITY              PIC S9(9) COMP.
           05  PAYP-STATUS-CODE           PIC X(3).
           05  PAYP-PORT-OF-LOADING       PIC X(5).
           05  PAYP-CREATED-TS            PIC X(26).
           05  PAYP-APPROVED-FLAG         PIC X.
           05  PAYP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYP-SURVEYOR-REF          PIC X(12).
           05  PAYP-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYP-FILLER          PIC X(32).
