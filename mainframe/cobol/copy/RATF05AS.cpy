      * ==================================================================
      * COPYBOOK : RATF05AS - EMEA1FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF05AS.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(12).
           05  RATF-LINE-COUNT            PIC S9(9) COMP.
           05  RATF-CARGO-CLASS           PIC X(4).
           05  RATF-CANCELLED-FLAG        PIC X.
           05  RATF-VESSEL-NAME           PIC X(40).
           05  RATF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATF-LIEN-FLAG             PIC X.
           05  RATF-EXPIRY-DATE           PIC 9(8).
           05  RATF-EXPIRY-DATE-R REDEFINES RATF-EXPIRY-DATE.
               10  RATF-YYYY  PIC 9(4).
               10  RATF-MM    PIC 99.
               10  RATF-DD    PIC 99.
           05  RATF-FILLER          PIC X(20).
