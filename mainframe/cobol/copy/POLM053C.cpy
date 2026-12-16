      * ==================================================================
      * COPYBOOK : POLM053C - EMEA1MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM053C.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(12).
           05  POLM-PORT-OF-DISCHARGE     PIC X(5).
           05  POLM-BROKER-REF            PIC X(14).
           05  POLM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLM-CREATED-TS            PIC X(26).
           05  POLM-UPDATED-TS            PIC X(26).
           05  POLM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLM-COUNTRY-CODE          PIC X(2).
           05  POLM-LIEN-FLAG             PIC X.
           05  POLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLM-FILLER          PIC X(16).
