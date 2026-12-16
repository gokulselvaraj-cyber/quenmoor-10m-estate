      * ==================================================================
      * COPYBOOK : PREM023H - AMER MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM023H.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(10).
           05  PREM-PORT-OF-LOADING       PIC X(5).
           05  PREM-PRIORITY              PIC S9(9) COMP.
           05  PREM-SURVEYOR-REF          PIC X(12).
           05  PREM-SETTLEMENT-DATE       PIC 9(8).
           05  PREM-SETTLEMENT-DATE-R REDEFINES PREM-SETTLEMENT-DATE.
               10  PREM-YYYY  PIC 9(4).
               10  PREM-MM    PIC 99.
               10  PREM-DD    PIC 99.
           05  PREM-CREATED-TS            PIC X(26).
           05  PREM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREM-EFFECTIVE-DATE        PIC 9(8).
           05  PREM-EFFECTIVE-DATE-R REDEFINES PREM-EFFECTIVE-DATE.
               10  PREM-YYYY  PIC 9(4).
               10  PREM-MM    PIC 99.
               10  PREM-DD    PIC 99.
           05  PREM-VESSEL-NAME           PIC X(40).
           05  PREM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREM-TREATY-REF            PIC X(12).
           05  PREM-QUANTITY              PIC S9(9) COMP.
           05  PREM-FILLER          PIC X(21).
