      * ==================================================================
      * COPYBOOK : TREL01KW - APAC LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL01KW.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(12).
           05  TREL-CARGO-CLASS           PIC X(4).
           05  TREL-APPROVED-FLAG         PIC X.
           05  TREL-LINE-COUNT            PIC S9(9) COMP.
           05  TREL-CREATED-BY            PIC X(12).
           05  TREL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREL-UPDATED-TS            PIC X(26).
           05  TREL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREL-PERIL-CODE            PIC X(4).
           05  TREL-EXPIRY-DATE           PIC 9(8).
           05  TREL-EXPIRY-DATE-R REDEFINES TREL-EXPIRY-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-FILLER          PIC X(24).
