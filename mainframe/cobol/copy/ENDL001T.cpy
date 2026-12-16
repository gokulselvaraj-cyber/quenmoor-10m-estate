      * ==================================================================
      * COPYBOOK : ENDL001T - LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL001T.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(16).
           05  ENDL-INSURED-NAME          PIC X(60).
           05  ENDL-REMARKS               PIC X(120).
           05  ENDL-CREATED-BY            PIC X(12).
           05  ENDL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDL-COUNTRY-CODE          PIC X(2).
           05  ENDL-CANCELLED-FLAG        PIC X.
           05  ENDL-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDL-SETTLEMENT-DATE       PIC 9(8).
           05  ENDL-SETTLEMENT-DATE-R REDEFINES ENDL-SETTLEMENT-DATE.
               10  ENDL-YYYY  PIC 9(4).
               10  ENDL-MM    PIC 99.
               10  ENDL-DD    PIC 99.
           05  ENDL-STATUS-CODE           PIC X(3).
           05  ENDL-EFFECTIVE-DATE        PIC 9(8).
           05  ENDL-EFFECTIVE-DATE-R REDEFINES ENDL-EFFECTIVE-DATE.
               10  ENDL-YYYY  PIC 9(4).
               10  ENDL-MM    PIC 99.
               10  ENDL-DD    PIC 99.
           05  ENDL-FILLER          PIC X(33).
