      * ==================================================================
      * COPYBOOK : LEDL0591 - EMEA1LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL0591.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(12).
           05  LEDL-INSURED-NAME          PIC X(60).
           05  LEDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDL-LIEN-FLAG             PIC X.
           05  LEDL-VESSEL-NAME           PIC X(40).
           05  LEDL-APPROVED-FLAG         PIC X.
           05  LEDL-CREATED-TS            PIC X(26).
           05  LEDL-QUANTITY              PIC S9(9) COMP.
           05  LEDL-VOYAGE-REF            PIC X(16).
           05  LEDL-CURRENCY-CODE         PIC X(3).
           05  LEDL-PORT-OF-LOADING       PIC X(5).
           05  LEDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDL-FILLER          PIC X(29).
