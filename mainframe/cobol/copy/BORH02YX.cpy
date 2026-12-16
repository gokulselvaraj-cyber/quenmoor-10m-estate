      * ==================================================================
      * COPYBOOK : BORH02YX - IBERIA HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH02YX.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(12).
           05  BORH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORH-VOYAGE-REF            PIC X(16).
           05  BORH-UPDATED-TS            PIC X(26).
           05  BORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORH-CREATED-TS            PIC X(26).
           05  BORH-CURRENCY-CODE         PIC X(3).
           05  BORH-EFFECTIVE-DATE        PIC 9(8).
           05  BORH-EFFECTIVE-DATE-R REDEFINES BORH-EFFECTIVE-DATE.
               10  BORH-YYYY  PIC 9(4).
               10  BORH-MM    PIC 99.
               10  BORH-DD    PIC 99.
           05  BORH-LIEN-FLAG             PIC X.
           05  BORH-SETTLEMENT-DATE       PIC 9(8).
           05  BORH-SETTLEMENT-DATE-R REDEFINES BORH-SETTLEMENT-DATE.
               10  BORH-YYYY  PIC 9(4).
               10  BORH-MM    PIC 99.
               10  BORH-DD    PIC 99.
           05  BORH-COUNTRY-CODE          PIC X(2).
           05  BORH-APPROVED-FLAG         PIC X.
           05  BORH-PERIL-CODE            PIC X(4).
           05  BORH-FILLER          PIC X(25).
