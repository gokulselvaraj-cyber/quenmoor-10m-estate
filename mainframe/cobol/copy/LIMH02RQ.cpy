      * ==================================================================
      * COPYBOOK : LIMH02RQ - NORDIC HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH02RQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(10).
           05  LIMH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMH-PORT-OF-LOADING       PIC X(5).
           05  LIMH-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMH-VESSEL-NAME           PIC X(40).
           05  LIMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMH-INSURED-NAME          PIC X(60).
           05  LIMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMH-FILLER          PIC X(30).
