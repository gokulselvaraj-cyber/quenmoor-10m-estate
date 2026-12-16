      * ==================================================================
      * COPYBOOK : LEDM03YD - BALTIC MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM03YD.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(16).
           05  LEDM-CURRENCY-CODE         PIC X(3).
           05  LEDM-COUNTRY-CODE          PIC X(2).
           05  LEDM-REMARKS               PIC X(120).
           05  LEDM-CANCELLED-FLAG        PIC X.
           05  LEDM-CREATED-BY            PIC X(12).
           05  LEDM-EFFECTIVE-DATE        PIC 9(8).
           05  LEDM-EFFECTIVE-DATE-R REDEFINES LEDM-EFFECTIVE-DATE.
               10  LEDM-YYYY  PIC 9(4).
               10  LEDM-MM    PIC 99.
               10  LEDM-DD    PIC 99.
           05  LEDM-PORT-OF-LOADING       PIC X(5).
           05  LEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDM-FILLER          PIC X(29).
