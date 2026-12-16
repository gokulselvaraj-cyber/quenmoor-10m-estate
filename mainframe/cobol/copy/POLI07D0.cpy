      * ==================================================================
      * COPYBOOK : POLI07D0 - IBERIA1INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI07D0.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(12).
           05  POLI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLI-APPROVED-FLAG         PIC X.
           05  POLI-VOYAGE-REF            PIC X(16).
           05  POLI-CURRENCY-CODE         PIC X(3).
           05  POLI-COUNTRY-CODE          PIC X(2).
           05  POLI-CARGO-CLASS           PIC X(4).
           05  POLI-PORT-OF-DISCHARGE     PIC X(5).
           05  POLI-FILLER          PIC X(28).
