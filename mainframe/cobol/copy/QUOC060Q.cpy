      * ==================================================================
      * COPYBOOK : QUOC060Q - APAC1CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC060Q.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(10).
           05  QUOC-EXPIRY-DATE           PIC 9(8).
           05  QUOC-EXPIRY-DATE-R REDEFINES QUOC-EXPIRY-DATE.
               10  QUOC-YYYY  PIC 9(4).
               10  QUOC-MM    PIC 99.
               10  QUOC-DD    PIC 99.
           05  QUOC-APPROVED-FLAG         PIC X.
           05  QUOC-REMARKS               PIC X(120).
           05  QUOC-SURVEYOR-REF          PIC X(12).
           05  QUOC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOC-EFFECTIVE-DATE        PIC 9(8).
           05  QUOC-EFFECTIVE-DATE-R REDEFINES QUOC-EFFECTIVE-DATE.
               10  QUOC-YYYY  PIC 9(4).
               10  QUOC-MM    PIC 99.
               10  QUOC-DD    PIC 99.
           05  QUOC-CONTACT-EMAIL         PIC X(80).
           05  QUOC-QUANTITY              PIC S9(9) COMP.
           05  QUOC-PERIL-CODE            PIC X(4).
           05  QUOC-INSURED-NAME          PIC X(60).
           05  QUOC-PORT-OF-LOADING       PIC X(5).
           05  QUOC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOC-FILLER          PIC X(18).
