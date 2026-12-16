      * ==================================================================
      * COPYBOOK : CONH06TY - NORDIC1HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH06TY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(12).
           05  CONH-APPROVED-FLAG         PIC X.
           05  CONH-BROKER-REF            PIC X(14).
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-TREATY-REF            PIC X(12).
           05  CONH-PERIL-CODE            PIC X(4).
           05  CONH-CURRENCY-CODE         PIC X(3).
           05  CONH-EFFECTIVE-DATE        PIC 9(8).
           05  CONH-EFFECTIVE-DATE-R REDEFINES CONH-EFFECTIVE-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-EXPIRY-DATE           PIC 9(8).
           05  CONH-EXPIRY-DATE-R REDEFINES CONH-EXPIRY-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-FILLER          PIC X(38).
