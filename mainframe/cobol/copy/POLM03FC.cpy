      * ==================================================================
      * COPYBOOK : POLM03FC - GULF MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM03FC.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(16).
           05  POLM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLM-VOYAGE-REF            PIC X(16).
           05  POLM-PRIORITY              PIC S9(9) COMP.
           05  POLM-CANCELLED-FLAG        PIC X.
           05  POLM-QUANTITY              PIC S9(9) COMP.
           05  POLM-CARGO-CLASS           PIC X(4).
           05  POLM-CURRENCY-CODE         PIC X(3).
           05  POLM-UPDATED-TS            PIC X(26).
           05  POLM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLM-FILLER          PIC X(16).
