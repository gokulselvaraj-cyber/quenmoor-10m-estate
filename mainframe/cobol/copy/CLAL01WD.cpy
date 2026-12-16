      * ==================================================================
      * COPYBOOK : CLAL01WD - AMER LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL01WD.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(10).
           05  CLAL-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAL-CONTACT-EMAIL         PIC X(80).
           05  CLAL-EFFECTIVE-DATE        PIC 9(8).
           05  CLAL-EFFECTIVE-DATE-R REDEFINES CLAL-EFFECTIVE-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-PERIL-CODE            PIC X(4).
           05  CLAL-COUNTRY-CODE          PIC X(2).
           05  CLAL-SURVEYOR-REF          PIC X(12).
           05  CLAL-CREATED-BY            PIC X(12).
           05  CLAL-CREATED-TS            PIC X(26).
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-FILLER          PIC X(29).
