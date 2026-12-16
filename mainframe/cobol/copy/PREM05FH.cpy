      * ==================================================================
      * COPYBOOK : PREM05FH - EMEA1MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM05FH.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(12).
           05  PREM-SETTLEMENT-DATE       PIC 9(8).
           05  PREM-SETTLEMENT-DATE-R REDEFINES PREM-SETTLEMENT-DATE.
               10  PREM-YYYY  PIC 9(4).
               10  PREM-MM    PIC 99.
               10  PREM-DD    PIC 99.
           05  PREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREM-REMARKS               PIC X(120).
           05  PREM-TREATY-REF            PIC X(12).
           05  PREM-UPDATED-TS            PIC X(26).
           05  PREM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREM-LIEN-FLAG             PIC X.
           05  PREM-EFFECTIVE-DATE        PIC 9(8).
           05  PREM-EFFECTIVE-DATE-R REDEFINES PREM-EFFECTIVE-DATE.
               10  PREM-YYYY  PIC 9(4).
               10  PREM-MM    PIC 99.
               10  PREM-DD    PIC 99.
           05  PREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREM-FILLER          PIC X(21).
