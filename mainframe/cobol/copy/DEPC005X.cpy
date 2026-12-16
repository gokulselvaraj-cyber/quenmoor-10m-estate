      * ==================================================================
      * COPYBOOK : DEPC005X - CARGO DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPC005X.
           05  DEPC-REC-TYPE        PIC X(2).
           05  DEPC-DEPOT-NO              PIC X(12).
           05  DEPC-CARGO-REF             PIC X(10).
           05  DEPC-PORT-OF-LOADING       PIC X(5).
           05  DEPC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPC-TREATY-REF            PIC X(12).
           05  DEPC-CONTACT-EMAIL         PIC X(80).
           05  DEPC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPC-UPDATED-TS            PIC X(26).
           05  DEPC-VESSEL-NAME           PIC X(40).
           05  DEPC-CARGO-CLASS           PIC X(4).
           05  DEPC-PERIL-CODE            PIC X(4).
           05  DEPC-EXPIRY-DATE           PIC 9(8).
           05  DEPC-EXPIRY-DATE-R REDEFINES DEPC-EXPIRY-DATE.
               10  DEPC-YYYY  PIC 9(4).
               10  DEPC-MM    PIC 99.
               10  DEPC-DD    PIC 99.
           05  DEPC-FILLER          PIC X(37).
