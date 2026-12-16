      * ==================================================================
      * COPYBOOK : TARL07UH - GULF1LIABILITY TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARL07UH.
           05  TARL-REC-TYPE        PIC X(2).
           05  TARL-TARIFF-NO             PIC X(12).
           05  TARL-LIABILITY-REF         PIC X(10).
           05  TARL-SURVEYOR-REF          PIC X(12).
           05  TARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARL-REMARKS               PIC X(120).
           05  TARL-EFFECTIVE-DATE        PIC 9(8).
           05  TARL-EFFECTIVE-DATE-R REDEFINES TARL-EFFECTIVE-DATE.
               10  TARL-YYYY  PIC 9(4).
               10  TARL-MM    PIC 99.
               10  TARL-DD    PIC 99.
           05  TARL-PERIL-CODE            PIC X(4).
           05  TARL-COUNTRY-CODE          PIC X(2).
           05  TARL-VOYAGE-REF            PIC X(16).
           05  TARL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARL-FILLER          PIC X(33).
