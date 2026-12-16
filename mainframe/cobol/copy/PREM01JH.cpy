      * ==================================================================
      * COPYBOOK : PREM01JH - APAC MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM01JH.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(12).
           05  PREM-APPROVED-FLAG         PIC X.
           05  PREM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREM-UPDATED-TS            PIC X(26).
           05  PREM-CREATED-BY            PIC X(12).
           05  PREM-LIEN-FLAG             PIC X.
           05  PREM-SURVEYOR-REF          PIC X(12).
           05  PREM-EFFECTIVE-DATE        PIC 9(8).
           05  PREM-EFFECTIVE-DATE-R REDEFINES PREM-EFFECTIVE-DATE.
               10  PREM-YYYY  PIC 9(4).
               10  PREM-MM    PIC 99.
               10  PREM-DD    PIC 99.
           05  PREM-COUNTRY-CODE          PIC X(2).
           05  PREM-CREATED-TS            PIC X(26).
           05  PREM-PRIORITY              PIC S9(9) COMP.
           05  PREM-BROKER-REF            PIC X(14).
           05  PREM-FILLER          PIC X(21).
