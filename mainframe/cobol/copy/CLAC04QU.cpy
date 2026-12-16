      * ==================================================================
      * COPYBOOK : CLAC04QU - LEVANT CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC04QU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAC-VOYAGE-REF            PIC X(16).
           05  CLAC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAC-CREATED-BY            PIC X(12).
           05  CLAC-CANCELLED-FLAG        PIC X.
           05  CLAC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAC-APPROVED-FLAG         PIC X.
           05  CLAC-PORT-OF-LOADING       PIC X(5).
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
           05  CLAC-CONTACT-EMAIL         PIC X(80).
           05  CLAC-FILLER          PIC X(22).
