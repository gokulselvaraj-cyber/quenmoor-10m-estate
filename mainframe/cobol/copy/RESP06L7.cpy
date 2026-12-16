      * ==================================================================
      * COPYBOOK : RESP06L7 - AMER1PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP06L7.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(12).
           05  RESP-UPDATED-TS            PIC X(26).
           05  RESP-LIEN-FLAG             PIC X.
           05  RESP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESP-CURRENCY-CODE         PIC X(3).
           05  RESP-REMARKS               PIC X(120).
           05  RESP-CREATED-BY            PIC X(12).
           05  RESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESP-EFFECTIVE-DATE        PIC 9(8).
           05  RESP-EFFECTIVE-DATE-R REDEFINES RESP-EFFECTIVE-DATE.
               10  RESP-YYYY  PIC 9(4).
               10  RESP-MM    PIC 99.
               10  RESP-DD    PIC 99.
           05  RESP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESP-CARGO-CLASS           PIC X(4).
           05  RESP-FILLER          PIC X(35).
