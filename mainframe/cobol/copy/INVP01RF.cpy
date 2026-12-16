      * ==================================================================
      * COPYBOOK : INVP01RF - AMER PROJECT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVP01RF.
           05  INVP-REC-TYPE        PIC X(2).
           05  INVP-INVOICE-NO            PIC X(12).
           05  INVP-PROJECT-REF           PIC X(10).
           05  INVP-PORT-OF-DISCHARGE     PIC X(5).
           05  INVP-PORT-OF-LOADING       PIC X(5).
           05  INVP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVP-SURVEYOR-REF          PIC X(12).
           05  INVP-REMARKS               PIC X(120).
           05  INVP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVP-UPDATED-TS            PIC X(26).
           05  INVP-FILLER          PIC X(19).
