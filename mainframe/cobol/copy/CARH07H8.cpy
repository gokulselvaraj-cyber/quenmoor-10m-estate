      * ==================================================================
      * COPYBOOK : CARH07H8 - IBERIA1HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH07H8.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(12).
           05  CARH-CONTACT-EMAIL         PIC X(80).
           05  CARH-EFFECTIVE-DATE        PIC 9(8).
           05  CARH-EFFECTIVE-DATE-R REDEFINES CARH-EFFECTIVE-DATE.
               10  CARH-YYYY  PIC 9(4).
               10  CARH-MM    PIC 99.
               10  CARH-DD    PIC 99.
           05  CARH-CREATED-TS            PIC X(26).
           05  CARH-PERIL-CODE            PIC X(4).
           05  CARH-UPDATED-TS            PIC X(26).
           05  CARH-CURRENCY-CODE         PIC X(3).
           05  CARH-CREATED-BY            PIC X(12).
           05  CARH-SURVEYOR-REF          PIC X(12).
           05  CARH-REMARKS               PIC X(120).
           05  CARH-CANCELLED-FLAG        PIC X.
           05  CARH-PORT-OF-LOADING       PIC X(5).
           05  CARH-FILLER          PIC X(36).
