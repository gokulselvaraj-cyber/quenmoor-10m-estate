      * ==================================================================
      * COPYBOOK : LEDM066D - AMER1MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM066D.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(10).
           05  LEDM-VOYAGE-REF            PIC X(16).
           05  LEDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDM-STATUS-CODE           PIC X(3).
           05  LEDM-CREATED-BY            PIC X(12).
           05  LEDM-REMARKS               PIC X(120).
           05  LEDM-SURVEYOR-REF          PIC X(12).
           05  LEDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDM-QUANTITY              PIC S9(9) COMP.
           05  LEDM-FILLER          PIC X(29).
