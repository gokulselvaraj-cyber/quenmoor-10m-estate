      * ==================================================================
      * COPYBOOK : CLAC02QD - NORDIC CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC02QD.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(16).
           05  CLAC-CURRENCY-CODE         PIC X(3).
           05  CLAC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAC-TREATY-REF            PIC X(12).
           05  CLAC-CANCELLED-FLAG        PIC X.
           05  CLAC-EXPIRY-DATE           PIC 9(8).
           05  CLAC-EXPIRY-DATE-R REDEFINES CLAC-EXPIRY-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-UPDATED-TS            PIC X(26).
           05  CLAC-QUANTITY              PIC S9(9) COMP.
           05  CLAC-FILLER          PIC X(29).
