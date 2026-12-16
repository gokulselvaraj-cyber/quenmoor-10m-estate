      * ==================================================================
      * COPYBOOK : MANC051Z - EMEA1CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC051Z.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(10).
           05  MANC-REMARKS               PIC X(120).
           05  MANC-LIEN-FLAG             PIC X.
           05  MANC-QUANTITY              PIC S9(9) COMP.
           05  MANC-CREATED-BY            PIC X(12).
           05  MANC-EFFECTIVE-DATE        PIC 9(8).
           05  MANC-EFFECTIVE-DATE-R REDEFINES MANC-EFFECTIVE-DATE.
               10  MANC-YYYY  PIC 9(4).
               10  MANC-MM    PIC 99.
               10  MANC-DD    PIC 99.
           05  MANC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANC-PERIL-CODE            PIC X(4).
           05  MANC-FILLER          PIC X(39).
