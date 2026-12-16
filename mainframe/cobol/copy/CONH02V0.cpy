      * ==================================================================
      * COPYBOOK : CONH02V0 - IBERIA HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH02V0.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(12).
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-UPDATED-TS            PIC X(26).
           05  CONH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONH-PORT-OF-DISCHARGE     PIC X(5).
           05  CONH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONH-VESSEL-NAME           PIC X(40).
           05  CONH-STATUS-CODE           PIC X(3).
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONH-CREATED-TS            PIC X(26).
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-FILLER          PIC X(28).
