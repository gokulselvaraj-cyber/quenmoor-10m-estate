      * ==================================================================
      * COPYBOOK : DEPH00RL - EMEA HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH00RL.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(16).
           05  DEPH-CANCELLED-FLAG        PIC X.
           05  DEPH-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPH-COUNTRY-CODE          PIC X(2).
           05  DEPH-CREATED-TS            PIC X(26).
           05  DEPH-EFFECTIVE-DATE        PIC 9(8).
           05  DEPH-EFFECTIVE-DATE-R REDEFINES DEPH-EFFECTIVE-DATE.
               10  DEPH-YYYY  PIC 9(4).
               10  DEPH-MM    PIC 99.
               10  DEPH-DD    PIC 99.
           05  DEPH-REMARKS               PIC X(120).
           05  DEPH-CURRENCY-CODE         PIC X(3).
           05  DEPH-FILLER          PIC X(25).
