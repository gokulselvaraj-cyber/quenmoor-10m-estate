      * ==================================================================
      * COPYBOOK : MANL05BZ - EMEA1LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL05BZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(10).
           05  MANL-CANCELLED-FLAG        PIC X.
           05  MANL-LINE-COUNT            PIC S9(9) COMP.
           05  MANL-INSURED-NAME          PIC X(60).
           05  MANL-VOYAGE-REF            PIC X(16).
           05  MANL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANL-UPDATED-TS            PIC X(26).
           05  MANL-PRIORITY              PIC S9(9) COMP.
           05  MANL-CARGO-CLASS           PIC X(4).
           05  MANL-SETTLEMENT-DATE       PIC 9(8).
           05  MANL-SETTLEMENT-DATE-R REDEFINES MANL-SETTLEMENT-DATE.
               10  MANL-YYYY  PIC 9(4).
               10  MANL-MM    PIC 99.
               10  MANL-DD    PIC 99.
           05  MANL-FILLER          PIC X(39).
