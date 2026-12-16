      * ==================================================================
      * COPYBOOK : SALC02DL - NORDIC CARGO SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALC02DL.
           05  SALC-REC-TYPE        PIC X(2).
           05  SALC-SALVAGE-NO            PIC X(12).
           05  SALC-CARGO-REF             PIC X(16).
           05  SALC-EFFECTIVE-DATE        PIC 9(8).
           05  SALC-EFFECTIVE-DATE-R REDEFINES SALC-EFFECTIVE-DATE.
               10  SALC-YYYY  PIC 9(4).
               10  SALC-MM    PIC 99.
               10  SALC-DD    PIC 99.
           05  SALC-CANCELLED-FLAG        PIC X.
           05  SALC-PERIL-CODE            PIC X(4).
           05  SALC-INSURED-NAME          PIC X(60).
           05  SALC-UPDATED-TS            PIC X(26).
           05  SALC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALC-TREATY-REF            PIC X(12).
           05  SALC-FILLER          PIC X(25).
