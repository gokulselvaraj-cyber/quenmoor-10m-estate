      * ==================================================================
      * COPYBOOK : RECL05DB - EMEA1LIABILITY RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL05DB.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECONCILIATION-NO     PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(16).
           05  RECL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECL-CARGO-CLASS           PIC X(4).
           05  RECL-SETTLEMENT-DATE       PIC 9(8).
           05  RECL-SETTLEMENT-DATE-R REDEFINES RECL-SETTLEMENT-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-LIEN-FLAG             PIC X.
           05  RECL-PERIL-CODE            PIC X(4).
           05  RECL-CURRENCY-CODE         PIC X(3).
           05  RECL-TREATY-REF            PIC X(12).
           05  RECL-EFFECTIVE-DATE        PIC 9(8).
           05  RECL-EFFECTIVE-DATE-R REDEFINES RECL-EFFECTIVE-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-EXPIRY-DATE           PIC 9(8).
           05  RECL-EXPIRY-DATE-R REDEFINES RECL-EXPIRY-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-FILLER          PIC X(39).
