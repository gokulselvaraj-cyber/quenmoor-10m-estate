      * ==================================================================
      * COPYBOOK : ENDH085H - GULF1HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH085H.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(10).
           05  ENDH-CANCELLED-FLAG        PIC X.
           05  ENDH-COUNTRY-CODE          PIC X(2).
           05  ENDH-CURRENCY-CODE         PIC X(3).
           05  ENDH-VOYAGE-REF            PIC X(16).
           05  ENDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDH-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDH-APPROVED-FLAG         PIC X.
           05  ENDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDH-FILLER          PIC X(21).
