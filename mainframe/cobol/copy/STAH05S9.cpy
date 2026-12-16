      * ==================================================================
      * COPYBOOK : STAH05S9 - APAC1HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH05S9.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(10).
           05  STAH-EFFECTIVE-DATE        PIC 9(8).
           05  STAH-EFFECTIVE-DATE-R REDEFINES STAH-EFFECTIVE-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-STATUS-CODE           PIC X(3).
           05  STAH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAH-PORT-OF-LOADING       PIC X(5).
           05  STAH-PORT-OF-DISCHARGE     PIC X(5).
           05  STAH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAH-PERIL-CODE            PIC X(4).
           05  STAH-APPROVED-FLAG         PIC X.
           05  STAH-FILLER          PIC X(25).
