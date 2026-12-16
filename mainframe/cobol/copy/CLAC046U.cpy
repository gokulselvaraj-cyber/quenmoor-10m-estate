      * ==================================================================
      * COPYBOOK : CLAC046U - BALTIC CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC046U.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-CREATED-BY            PIC X(12).
           05  CLAC-CARGO-CLASS           PIC X(4).
           05  CLAC-INSURED-NAME          PIC X(60).
           05  CLAC-EXPIRY-DATE           PIC 9(8).
           05  CLAC-EXPIRY-DATE-R REDEFINES CLAC-EXPIRY-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-PERIL-CODE            PIC X(4).
           05  CLAC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAC-QUANTITY              PIC S9(9) COMP.
           05  CLAC-CANCELLED-FLAG        PIC X.
           05  CLAC-FILLER          PIC X(22).
