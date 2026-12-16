      * ==================================================================
      * COPYBOOK : CLAC06YU - NORDIC1CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC06YU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-EXPIRY-DATE           PIC 9(8).
           05  CLAC-EXPIRY-DATE-R REDEFINES CLAC-EXPIRY-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-EFFECTIVE-DATE        PIC 9(8).
           05  CLAC-EFFECTIVE-DATE-R REDEFINES CLAC-EFFECTIVE-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAC-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAC-UPDATED-TS            PIC X(26).
           05  CLAC-TREATY-REF            PIC X(12).
           05  CLAC-CARGO-CLASS           PIC X(4).
           05  CLAC-INSURED-NAME          PIC X(60).
           05  CLAC-APPROVED-FLAG         PIC X.
           05  CLAC-CURRENCY-CODE         PIC X(3).
           05  CLAC-FILLER          PIC X(22).
