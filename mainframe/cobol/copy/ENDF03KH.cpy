      * ==================================================================
      * COPYBOOK : ENDF03KH - GULF FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF03KH.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(12).
           05  ENDF-CARGO-CLASS           PIC X(4).
           05  ENDF-COUNTRY-CODE          PIC X(2).
           05  ENDF-EFFECTIVE-DATE        PIC 9(8).
           05  ENDF-EFFECTIVE-DATE-R REDEFINES ENDF-EFFECTIVE-DATE.
               10  ENDF-YYYY  PIC 9(4).
               10  ENDF-MM    PIC 99.
               10  ENDF-DD    PIC 99.
           05  ENDF-PERIL-CODE            PIC X(4).
           05  ENDF-CREATED-BY            PIC X(12).
           05  ENDF-INSURED-NAME          PIC X(60).
           05  ENDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDF-FILLER          PIC X(33).
