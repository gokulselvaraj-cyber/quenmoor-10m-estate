      * ==================================================================
      * COPYBOOK : TARL02AH - NORDIC LIABILITY TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARL02AH.
           05  TARL-REC-TYPE        PIC X(2).
           05  TARL-TARIFF-NO             PIC X(12).
           05  TARL-LIABILITY-REF         PIC X(12).
           05  TARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARL-COUNTRY-CODE          PIC X(2).
           05  TARL-PRIORITY              PIC S9(9) COMP.
           05  TARL-INSURED-NAME          PIC X(60).
           05  TARL-VESSEL-NAME           PIC X(40).
           05  TARL-CONTACT-EMAIL         PIC X(80).
           05  TARL-PORT-OF-DISCHARGE     PIC X(5).
           05  TARL-CURRENCY-CODE         PIC X(3).
           05  TARL-EFFECTIVE-DATE        PIC 9(8).
           05  TARL-EFFECTIVE-DATE-R REDEFINES TARL-EFFECTIVE-DATE.
               10  TARL-YYYY  PIC 9(4).
               10  TARL-MM    PIC 99.
               10  TARL-DD    PIC 99.
           05  TARL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARL-PERIL-CODE            PIC X(4).
           05  TARL-SURVEYOR-REF          PIC X(12).
           05  TARL-FILLER          PIC X(33).
