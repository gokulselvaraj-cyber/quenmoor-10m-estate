      * ==================================================================
      * COPYBOOK : BORC0559 - EMEA1CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC0559.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(12).
           05  BORC-EXPIRY-DATE           PIC 9(8).
           05  BORC-EXPIRY-DATE-R REDEFINES BORC-EXPIRY-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-EFFECTIVE-DATE        PIC 9(8).
           05  BORC-EFFECTIVE-DATE-R REDEFINES BORC-EFFECTIVE-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORC-CREATED-TS            PIC X(26).
           05  BORC-VOYAGE-REF            PIC X(16).
           05  BORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORC-CONTACT-EMAIL         PIC X(80).
           05  BORC-COUNTRY-CODE          PIC X(2).
           05  BORC-STATUS-CODE           PIC X(3).
           05  BORC-FILLER          PIC X(37).
