      * ==================================================================
      * COPYBOOK : PREM06JH - AMER1MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM06JH.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(16).
           05  PREM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREM-CURRENCY-CODE         PIC X(3).
           05  PREM-STATUS-CODE           PIC X(3).
           05  PREM-LIEN-FLAG             PIC X.
           05  PREM-REMARKS               PIC X(120).
           05  PREM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREM-CANCELLED-FLAG        PIC X.
           05  PREM-UPDATED-TS            PIC X(26).
           05  PREM-CARGO-CLASS           PIC X(4).
           05  PREM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREM-INSURED-NAME          PIC X(60).
           05  PREM-FILLER          PIC X(21).
