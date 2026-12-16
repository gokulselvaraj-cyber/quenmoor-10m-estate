      * ==================================================================
      * COPYBOOK : LIMH03VQ - GULF HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH03VQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(10).
           05  LIMH-VOYAGE-REF            PIC X(16).
           05  LIMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMH-CREATED-BY            PIC X(12).
           05  LIMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMH-LIEN-FLAG             PIC X.
           05  LIMH-UPDATED-TS            PIC X(26).
           05  LIMH-CREATED-TS            PIC X(26).
           05  LIMH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMH-VESSEL-NAME           PIC X(40).
           05  LIMH-CURRENCY-CODE         PIC X(3).
           05  LIMH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMH-FILLER          PIC X(30).
