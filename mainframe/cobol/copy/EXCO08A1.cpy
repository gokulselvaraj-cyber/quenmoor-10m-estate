      * ==================================================================
      * COPYBOOK : EXCO08A1 - GULF1OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO08A1.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(12).
           05  EXCO-INSURED-NAME          PIC X(60).
           05  EXCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-COUNTRY-CODE          PIC X(2).
           05  EXCO-VESSEL-NAME           PIC X(40).
           05  EXCO-CURRENCY-CODE         PIC X(3).
           05  EXCO-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCO-SURVEYOR-REF          PIC X(12).
           05  EXCO-FILLER          PIC X(17).
