      * ==================================================================
      * COPYBOOK : HOLH07CB - IBERIA1HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH07CB.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(16).
           05  HOLH-CREATED-TS            PIC X(26).
           05  HOLH-PERIL-CODE            PIC X(4).
           05  HOLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLH-CANCELLED-FLAG        PIC X.
           05  HOLH-LIEN-FLAG             PIC X.
           05  HOLH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLH-VESSEL-NAME           PIC X(40).
           05  HOLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLH-LINE-COUNT            PIC S9(9) COMP.
           05  HOLH-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLH-FILLER          PIC X(27).
