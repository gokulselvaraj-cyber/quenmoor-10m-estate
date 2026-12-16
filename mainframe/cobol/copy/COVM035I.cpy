      * ==================================================================
      * COPYBOOK : COVM035I - IBERIA MARINE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVM035I.
           05  COVM-REC-TYPE        PIC X(2).
           05  COVM-COVERAGE-NO           PIC X(12).
           05  COVM-MARINE-REF            PIC X(12).
           05  COVM-UPDATED-TS            PIC X(26).
           05  COVM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVM-TREATY-REF            PIC X(12).
           05  COVM-CURRENCY-CODE         PIC X(3).
           05  COVM-VOYAGE-REF            PIC X(16).
           05  COVM-FILLER          PIC X(22).
