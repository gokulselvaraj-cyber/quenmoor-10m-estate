      * ==================================================================
      * COPYBOOK : RENH04UH - LEVANT HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH04UH.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(16).
           05  RENH-SURVEYOR-REF          PIC X(12).
           05  RENH-CONTACT-EMAIL         PIC X(80).
           05  RENH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENH-INSURED-NAME          PIC X(60).
           05  RENH-COUNTRY-CODE          PIC X(2).
           05  RENH-PORT-OF-LOADING       PIC X(5).
           05  RENH-REMARKS               PIC X(120).
           05  RENH-SETTLEMENT-DATE       PIC 9(8).
           05  RENH-SETTLEMENT-DATE-R REDEFINES RENH-SETTLEMENT-DATE.
               10  RENH-YYYY  PIC 9(4).
               10  RENH-MM    PIC 99.
               10  RENH-DD    PIC 99.
           05  RENH-PRIORITY              PIC S9(9) COMP.
           05  RENH-PERIL-CODE            PIC X(4).
           05  RENH-CREATED-BY            PIC X(12).
           05  RENH-FILLER          PIC X(33).
