      * ==================================================================
      * COPYBOOK : EXCF05D3 - EMEA1FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF05D3.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-CARGO-CLASS           PIC X(4).
           05  EXCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCF-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-CREATED-TS            PIC X(26).
           05  EXCF-PERIL-CODE            PIC X(4).
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-INSURED-NAME          PIC X(60).
           05  EXCF-VOYAGE-REF            PIC X(16).
           05  EXCF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCF-LINE-COUNT            PIC S9(9) COMP.
           05  EXCF-FILLER          PIC X(31).
