      * ==================================================================
      * COPYBOOK : QUOC06KQ - AMER1CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC06KQ.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(12).
           05  QUOC-PRIORITY              PIC S9(9) COMP.
           05  QUOC-CARGO-CLASS           PIC X(4).
           05  QUOC-CONTACT-EMAIL         PIC X(80).
           05  QUOC-APPROVED-FLAG         PIC X.
           05  QUOC-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOC-EFFECTIVE-DATE        PIC 9(8).
           05  QUOC-EFFECTIVE-DATE-R REDEFINES QUOC-EFFECTIVE-DATE.
               10  QUOC-YYYY  PIC 9(4).
               10  QUOC-MM    PIC 99.
               10  QUOC-DD    PIC 99.
           05  QUOC-TREATY-REF            PIC X(12).
           05  QUOC-CREATED-BY            PIC X(12).
           05  QUOC-FILLER          PIC X(18).
