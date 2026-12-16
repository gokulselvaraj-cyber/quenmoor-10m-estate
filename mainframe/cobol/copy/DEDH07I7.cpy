      * ==================================================================
      * COPYBOOK : DEDH07I7 - IBERIA1HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH07I7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(10).
           05  DEDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDH-PORT-OF-LOADING       PIC X(5).
           05  DEDH-UPDATED-TS            PIC X(26).
           05  DEDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDH-VESSEL-NAME           PIC X(40).
           05  DEDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDH-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDH-COUNTRY-CODE          PIC X(2).
           05  DEDH-APPROVED-FLAG         PIC X.
           05  DEDH-FILLER          PIC X(23).
