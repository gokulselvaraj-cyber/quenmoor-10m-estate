      * ==================================================================
      * COPYBOOK : SURC03PS - GULF CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC03PS.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(12).
           05  SURC-VOYAGE-REF            PIC X(16).
           05  SURC-LIEN-FLAG             PIC X.
           05  SURC-CREATED-BY            PIC X(12).
           05  SURC-COUNTRY-CODE          PIC X(2).
           05  SURC-CARGO-CLASS           PIC X(4).
           05  SURC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURC-PERIL-CODE            PIC X(4).
           05  SURC-EFFECTIVE-DATE        PIC 9(8).
           05  SURC-EFFECTIVE-DATE-R REDEFINES SURC-EFFECTIVE-DATE.
               10  SURC-YYYY  PIC 9(4).
               10  SURC-MM    PIC 99.
               10  SURC-DD    PIC 99.
           05  SURC-FILLER          PIC X(32).
