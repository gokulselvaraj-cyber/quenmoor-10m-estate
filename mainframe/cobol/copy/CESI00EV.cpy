      * ==================================================================
      * COPYBOOK : CESI00EV - INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI00EV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(10).
           05  CESI-PORT-OF-DISCHARGE     PIC X(5).
           05  CESI-STATUS-CODE           PIC X(3).
           05  CESI-EFFECTIVE-DATE        PIC 9(8).
           05  CESI-EFFECTIVE-DATE-R REDEFINES CESI-EFFECTIVE-DATE.
               10  CESI-YYYY  PIC 9(4).
               10  CESI-MM    PIC 99.
               10  CESI-DD    PIC 99.
           05  CESI-CANCELLED-FLAG        PIC X.
           05  CESI-CREATED-BY            PIC X(12).
           05  CESI-TREATY-REF            PIC X(12).
           05  CESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESI-INSURED-NAME          PIC X(60).
           05  CESI-UPDATED-TS            PIC X(26).
           05  CESI-FILLER          PIC X(23).
