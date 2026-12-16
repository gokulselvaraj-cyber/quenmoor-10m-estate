      * ==================================================================
      * COPYBOOK : MANC05LZ - APAC1CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC05LZ.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(16).
           05  MANC-BROKER-REF            PIC X(14).
           05  MANC-PORT-OF-LOADING       PIC X(5).
           05  MANC-CREATED-TS            PIC X(26).
           05  MANC-LIEN-FLAG             PIC X.
           05  MANC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANC-CANCELLED-FLAG        PIC X.
           05  MANC-LINE-COUNT            PIC S9(9) COMP.
           05  MANC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANC-REMARKS               PIC X(120).
           05  MANC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANC-SETTLEMENT-DATE       PIC 9(8).
           05  MANC-SETTLEMENT-DATE-R REDEFINES MANC-SETTLEMENT-DATE.
               10  MANC-YYYY  PIC 9(4).
               10  MANC-MM    PIC 99.
               10  MANC-DD    PIC 99.
           05  MANC-FILLER          PIC X(39).
