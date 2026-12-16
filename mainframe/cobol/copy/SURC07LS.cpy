      * ==================================================================
      * COPYBOOK : SURC07LS - IBERIA1CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC07LS.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(10).
           05  SURC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURC-EXPIRY-DATE           PIC 9(8).
           05  SURC-EXPIRY-DATE-R REDEFINES SURC-EXPIRY-DATE.
               10  SURC-YYYY  PIC 9(4).
               10  SURC-MM    PIC 99.
               10  SURC-DD    PIC 99.
           05  SURC-REMARKS               PIC X(120).
           05  SURC-PERIL-CODE            PIC X(4).
           05  SURC-CARGO-CLASS           PIC X(4).
           05  SURC-APPROVED-FLAG         PIC X.
           05  SURC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURC-PORT-OF-LOADING       PIC X(5).
           05  SURC-FILLER          PIC X(32).
