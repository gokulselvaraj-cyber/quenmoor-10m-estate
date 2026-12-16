      * ==================================================================
      * COPYBOOK : PREM03RH - GULF MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM03RH.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(12).
           05  PREM-CANCELLED-FLAG        PIC X.
           05  PREM-CREATED-TS            PIC X(26).
           05  PREM-VOYAGE-REF            PIC X(16).
           05  PREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREM-UPDATED-TS            PIC X(26).
           05  PREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREM-LINE-COUNT            PIC S9(9) COMP.
           05  PREM-FILLER          PIC X(21).
