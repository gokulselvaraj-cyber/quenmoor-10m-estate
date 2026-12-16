      * ==================================================================
      * COPYBOOK : TARP078T - IBERIA1PROJECT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARP078T.
           05  TARP-REC-TYPE        PIC X(2).
           05  TARP-TARIFF-NO             PIC X(12).
           05  TARP-PROJECT-REF           PIC X(16).
           05  TARP-APPROVED-FLAG         PIC X.
           05  TARP-LIEN-FLAG             PIC X.
           05  TARP-CREATED-TS            PIC X(26).
           05  TARP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARP-PERIL-CODE            PIC X(4).
           05  TARP-VESSEL-NAME           PIC X(40).
           05  TARP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARP-PORT-OF-DISCHARGE     PIC X(5).
           05  TARP-UPDATED-TS            PIC X(26).
           05  TARP-FILLER          PIC X(21).
