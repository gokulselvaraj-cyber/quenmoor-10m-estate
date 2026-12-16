      * ==================================================================
      * COPYBOOK : ADJH04FE - BALTIC HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH04FE.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(10).
           05  ADJH-CARGO-CLASS           PIC X(4).
           05  ADJH-CREATED-BY            PIC X(12).
           05  ADJH-COUNTRY-CODE          PIC X(2).
           05  ADJH-EXPIRY-DATE           PIC 9(8).
           05  ADJH-EXPIRY-DATE-R REDEFINES ADJH-EXPIRY-DATE.
               10  ADJH-YYYY  PIC 9(4).
               10  ADJH-MM    PIC 99.
               10  ADJH-DD    PIC 99.
           05  ADJH-CANCELLED-FLAG        PIC X.
           05  ADJH-EFFECTIVE-DATE        PIC 9(8).
           05  ADJH-EFFECTIVE-DATE-R REDEFINES ADJH-EFFECTIVE-DATE.
               10  ADJH-YYYY  PIC 9(4).
               10  ADJH-MM    PIC 99.
               10  ADJH-DD    PIC 99.
           05  ADJH-PERIL-CODE            PIC X(4).
           05  ADJH-CURRENCY-CODE         PIC X(3).
           05  ADJH-PORT-OF-LOADING       PIC X(5).
           05  ADJH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJH-REMARKS               PIC X(120).
           05  ADJH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJH-FILLER          PIC X(18).
