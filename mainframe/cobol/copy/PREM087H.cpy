      * ==================================================================
      * COPYBOOK : PREM087H - GULF1MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM087H.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(16).
           05  PREM-LIEN-FLAG             PIC X.
           05  PREM-INSURED-NAME          PIC X(60).
           05  PREM-CANCELLED-FLAG        PIC X.
           05  PREM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREM-COUNTRY-CODE          PIC X(2).
           05  PREM-PORT-OF-LOADING       PIC X(5).
           05  PREM-UPDATED-TS            PIC X(26).
           05  PREM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREM-EXPIRY-DATE           PIC 9(8).
           05  PREM-EXPIRY-DATE-R REDEFINES PREM-EXPIRY-DATE.
               10  PREM-YYYY  PIC 9(4).
               10  PREM-MM    PIC 99.
               10  PREM-DD    PIC 99.
           05  PREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREM-FILLER          PIC X(21).
