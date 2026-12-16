      * ==================================================================
      * COPYBOOK : DEDC07GJ - IBERIA1CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC07GJ.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(16).
           05  DEDC-STATUS-CODE           PIC X(3).
           05  DEDC-LIEN-FLAG             PIC X.
           05  DEDC-UPDATED-TS            PIC X(26).
           05  DEDC-EFFECTIVE-DATE        PIC 9(8).
           05  DEDC-EFFECTIVE-DATE-R REDEFINES DEDC-EFFECTIVE-DATE.
               10  DEDC-YYYY  PIC 9(4).
               10  DEDC-MM    PIC 99.
               10  DEDC-DD    PIC 99.
           05  DEDC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDC-LINE-COUNT            PIC S9(9) COMP.
           05  DEDC-SURVEYOR-REF          PIC X(12).
           05  DEDC-EXPIRY-DATE           PIC 9(8).
           05  DEDC-EXPIRY-DATE-R REDEFINES DEDC-EXPIRY-DATE.
               10  DEDC-YYYY  PIC 9(4).
               10  DEDC-MM    PIC 99.
               10  DEDC-DD    PIC 99.
           05  DEDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDC-CANCELLED-FLAG        PIC X.
           05  DEDC-PERIL-CODE            PIC X(4).
           05  DEDC-FILLER          PIC X(35).
