      * ==================================================================
      * COPYBOOK : SLIC05X5 - APAC1CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC05X5.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(10).
           05  SLIC-VESSEL-NAME           PIC X(40).
           05  SLIC-CARGO-CLASS           PIC X(4).
           05  SLIC-CANCELLED-FLAG        PIC X.
           05  SLIC-QUANTITY              PIC S9(9) COMP.
           05  SLIC-TREATY-REF            PIC X(12).
           05  SLIC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIC-EFFECTIVE-DATE        PIC 9(8).
           05  SLIC-EFFECTIVE-DATE-R REDEFINES SLIC-EFFECTIVE-DATE.
               10  SLIC-YYYY  PIC 9(4).
               10  SLIC-MM    PIC 99.
               10  SLIC-DD    PIC 99.
           05  SLIC-FILLER          PIC X(33).
