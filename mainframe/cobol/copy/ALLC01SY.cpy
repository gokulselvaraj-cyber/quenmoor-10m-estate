      * ==================================================================
      * COPYBOOK : ALLC01SY - AMER CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC01SY.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(10).
           05  ALLC-EFFECTIVE-DATE        PIC 9(8).
           05  ALLC-EFFECTIVE-DATE-R REDEFINES ALLC-EFFECTIVE-DATE.
               10  ALLC-YYYY  PIC 9(4).
               10  ALLC-MM    PIC 99.
               10  ALLC-DD    PIC 99.
           05  ALLC-PRIORITY              PIC S9(9) COMP.
           05  ALLC-CANCELLED-FLAG        PIC X.
           05  ALLC-REMARKS               PIC X(120).
           05  ALLC-QUANTITY              PIC S9(9) COMP.
           05  ALLC-EXPIRY-DATE           PIC 9(8).
           05  ALLC-EXPIRY-DATE-R REDEFINES ALLC-EXPIRY-DATE.
               10  ALLC-YYYY  PIC 9(4).
               10  ALLC-MM    PIC 99.
               10  ALLC-DD    PIC 99.
           05  ALLC-SETTLEMENT-DATE       PIC 9(8).
           05  ALLC-SETTLEMENT-DATE-R REDEFINES ALLC-SETTLEMENT-DATE.
               10  ALLC-YYYY  PIC 9(4).
               10  ALLC-MM    PIC 99.
               10  ALLC-DD    PIC 99.
           05  ALLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLC-APPROVED-FLAG         PIC X.
           05  ALLC-FILLER          PIC X(26).
