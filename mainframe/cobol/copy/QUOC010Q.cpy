      * ==================================================================
      * COPYBOOK : QUOC010Q - EMEA CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC010Q.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(16).
           05  QUOC-VOYAGE-REF            PIC X(16).
           05  QUOC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOC-EXPIRY-DATE           PIC 9(8).
           05  QUOC-EXPIRY-DATE-R REDEFINES QUOC-EXPIRY-DATE.
               10  QUOC-YYYY  PIC 9(4).
               10  QUOC-MM    PIC 99.
               10  QUOC-DD    PIC 99.
           05  QUOC-LINE-COUNT            PIC S9(9) COMP.
           05  QUOC-VESSEL-NAME           PIC X(40).
           05  QUOC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOC-APPROVED-FLAG         PIC X.
           05  QUOC-LIEN-FLAG             PIC X.
           05  QUOC-EFFECTIVE-DATE        PIC 9(8).
           05  QUOC-EFFECTIVE-DATE-R REDEFINES QUOC-EFFECTIVE-DATE.
               10  QUOC-YYYY  PIC 9(4).
               10  QUOC-MM    PIC 99.
               10  QUOC-DD    PIC 99.
           05  QUOC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOC-FILLER          PIC X(18).
