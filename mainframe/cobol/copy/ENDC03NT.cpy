      * ==================================================================
      * COPYBOOK : ENDC03NT - GULF CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC03NT.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(10).
           05  ENDC-REMARKS               PIC X(120).
           05  ENDC-UPDATED-TS            PIC X(26).
           05  ENDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDC-CREATED-TS            PIC X(26).
           05  ENDC-EXPIRY-DATE           PIC 9(8).
           05  ENDC-EXPIRY-DATE-R REDEFINES ENDC-EXPIRY-DATE.
               10  ENDC-YYYY  PIC 9(4).
               10  ENDC-MM    PIC 99.
               10  ENDC-DD    PIC 99.
           05  ENDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDC-PORT-OF-LOADING       PIC X(5).
           05  ENDC-CREATED-BY            PIC X(12).
           05  ENDC-LIEN-FLAG             PIC X.
           05  ENDC-CANCELLED-FLAG        PIC X.
           05  ENDC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDC-LINE-COUNT            PIC S9(9) COMP.
           05  ENDC-FILLER          PIC X(33).
