      * ==================================================================
      * COPYBOOK : MANL03NZ - GULF LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL03NZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(10).
           05  MANL-SURVEYOR-REF          PIC X(12).
           05  MANL-PRIORITY              PIC S9(9) COMP.
           05  MANL-PORT-OF-DISCHARGE     PIC X(5).
           05  MANL-LINE-COUNT            PIC S9(9) COMP.
           05  MANL-EXPIRY-DATE           PIC 9(8).
           05  MANL-EXPIRY-DATE-R REDEFINES MANL-EXPIRY-DATE.
               10  MANL-YYYY  PIC 9(4).
               10  MANL-MM    PIC 99.
               10  MANL-DD    PIC 99.
           05  MANL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANL-PORT-OF-LOADING       PIC X(5).
           05  MANL-CREATED-TS            PIC X(26).
           05  MANL-PERIL-CODE            PIC X(4).
           05  MANL-CARGO-CLASS           PIC X(4).
           05  MANL-FILLER          PIC X(39).
