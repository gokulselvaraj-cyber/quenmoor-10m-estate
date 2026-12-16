      * ==================================================================
      * COPYBOOK : CLAC02IU - NORDIC CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC02IU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAC-CURRENCY-CODE         PIC X(3).
           05  CLAC-EFFECTIVE-DATE        PIC 9(8).
           05  CLAC-EFFECTIVE-DATE-R REDEFINES CLAC-EFFECTIVE-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-QUANTITY              PIC S9(9) COMP.
           05  CLAC-PRIORITY              PIC S9(9) COMP.
           05  CLAC-LIEN-FLAG             PIC X.
           05  CLAC-CONTACT-EMAIL         PIC X(80).
           05  CLAC-INSURED-NAME          PIC X(60).
           05  CLAC-FILLER          PIC X(22).
