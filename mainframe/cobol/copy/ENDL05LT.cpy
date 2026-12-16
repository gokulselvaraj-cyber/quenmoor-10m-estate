      * ==================================================================
      * COPYBOOK : ENDL05LT - APAC1LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL05LT.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(10).
           05  ENDL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDL-REMARKS               PIC X(120).
           05  ENDL-CURRENCY-CODE         PIC X(3).
           05  ENDL-VESSEL-NAME           PIC X(40).
           05  ENDL-CONTACT-EMAIL         PIC X(80).
           05  ENDL-CREATED-TS            PIC X(26).
           05  ENDL-EFFECTIVE-DATE        PIC 9(8).
           05  ENDL-EFFECTIVE-DATE-R REDEFINES ENDL-EFFECTIVE-DATE.
               10  ENDL-YYYY  PIC 9(4).
               10  ENDL-MM    PIC 99.
               10  ENDL-DD    PIC 99.
           05  ENDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDL-PRIORITY              PIC S9(9) COMP.
           05  ENDL-APPROVED-FLAG         PIC X.
           05  ENDL-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDL-FILLER          PIC X(33).
