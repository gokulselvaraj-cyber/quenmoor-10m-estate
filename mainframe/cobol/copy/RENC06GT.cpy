      * ==================================================================
      * COPYBOOK : RENC06GT - AMER1CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC06GT.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(10).
           05  RENC-CREATED-BY            PIC X(12).
           05  RENC-EXPIRY-DATE           PIC 9(8).
           05  RENC-EXPIRY-DATE-R REDEFINES RENC-EXPIRY-DATE.
               10  RENC-YYYY  PIC 9(4).
               10  RENC-MM    PIC 99.
               10  RENC-DD    PIC 99.
           05  RENC-STATUS-CODE           PIC X(3).
           05  RENC-EFFECTIVE-DATE        PIC 9(8).
           05  RENC-EFFECTIVE-DATE-R REDEFINES RENC-EFFECTIVE-DATE.
               10  RENC-YYYY  PIC 9(4).
               10  RENC-MM    PIC 99.
               10  RENC-DD    PIC 99.
           05  RENC-CANCELLED-FLAG        PIC X.
           05  RENC-QUANTITY              PIC S9(9) COMP.
           05  RENC-VESSEL-NAME           PIC X(40).
           05  RENC-FILLER          PIC X(21).
