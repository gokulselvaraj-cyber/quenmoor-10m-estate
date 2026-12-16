      * ==================================================================
      * COPYBOOK : SLIC06H5 - AMER1CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC06H5.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(10).
           05  SLIC-EXPIRY-DATE           PIC 9(8).
           05  SLIC-EXPIRY-DATE-R REDEFINES SLIC-EXPIRY-DATE.
               10  SLIC-YYYY  PIC 9(4).
               10  SLIC-MM    PIC 99.
               10  SLIC-DD    PIC 99.
           05  SLIC-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIC-TREATY-REF            PIC X(12).
           05  SLIC-QUANTITY              PIC S9(9) COMP.
           05  SLIC-PORT-OF-LOADING       PIC X(5).
           05  SLIC-EFFECTIVE-DATE        PIC 9(8).
           05  SLIC-EFFECTIVE-DATE-R REDEFINES SLIC-EFFECTIVE-DATE.
               10  SLIC-YYYY  PIC 9(4).
               10  SLIC-MM    PIC 99.
               10  SLIC-DD    PIC 99.
           05  SLIC-INSURED-NAME          PIC X(60).
           05  SLIC-REMARKS               PIC X(120).
           05  SLIC-FILLER          PIC X(33).
