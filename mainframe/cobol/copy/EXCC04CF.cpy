      * ==================================================================
      * COPYBOOK : EXCC04CF - BALTIC CARGO EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC04CF.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCESS-NO             PIC X(12).
           05  EXCC-CARGO-REF             PIC X(10).
           05  EXCC-VOYAGE-REF            PIC X(16).
           05  EXCC-CANCELLED-FLAG        PIC X.
           05  EXCC-CREATED-TS            PIC X(26).
           05  EXCC-PERIL-CODE            PIC X(4).
           05  EXCC-CONTACT-EMAIL         PIC X(80).
           05  EXCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCC-APPROVED-FLAG         PIC X.
           05  EXCC-EXPIRY-DATE           PIC 9(8).
           05  EXCC-EXPIRY-DATE-R REDEFINES EXCC-EXPIRY-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-CARGO-CLASS           PIC X(4).
           05  EXCC-FILLER          PIC X(31).
