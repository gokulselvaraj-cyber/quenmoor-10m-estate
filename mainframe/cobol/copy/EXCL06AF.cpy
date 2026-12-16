      * ==================================================================
      * COPYBOOK : EXCL06AF - AMER1LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL06AF.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(10).
           05  EXCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCL-CURRENCY-CODE         PIC X(3).
           05  EXCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCL-APPROVED-FLAG         PIC X.
           05  EXCL-CONTACT-EMAIL         PIC X(80).
           05  EXCL-SURVEYOR-REF          PIC X(12).
           05  EXCL-CREATED-BY            PIC X(12).
           05  EXCL-EXPIRY-DATE           PIC 9(8).
           05  EXCL-EXPIRY-DATE-R REDEFINES EXCL-EXPIRY-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-CARGO-CLASS           PIC X(4).
           05  EXCL-VESSEL-NAME           PIC X(40).
           05  EXCL-PERIL-CODE            PIC X(4).
           05  EXCL-FILLER          PIC X(31).
