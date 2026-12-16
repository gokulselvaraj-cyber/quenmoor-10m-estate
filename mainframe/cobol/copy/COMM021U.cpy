      * ==================================================================
      * COPYBOOK : COMM021U - AMER MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM021U.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(10).
           05  COMM-CURRENCY-CODE         PIC X(3).
           05  COMM-PRIORITY              PIC S9(9) COMP.
           05  COMM-INSURED-NAME          PIC X(60).
           05  COMM-CREATED-BY            PIC X(12).
           05  COMM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMM-PORT-OF-DISCHARGE     PIC X(5).
           05  COMM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMM-PORT-OF-LOADING       PIC X(5).
           05  COMM-UPDATED-TS            PIC X(26).
           05  COMM-FILLER          PIC X(34).
