      * ==================================================================
      * COPYBOOK : QUOH01ME - APAC HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH01ME.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(12).
           05  QUOH-SURVEYOR-REF          PIC X(12).
           05  QUOH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOH-CARGO-CLASS           PIC X(4).
           05  QUOH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOH-CREATED-TS            PIC X(26).
           05  QUOH-LINE-COUNT            PIC S9(9) COMP.
           05  QUOH-EFFECTIVE-DATE        PIC 9(8).
           05  QUOH-EFFECTIVE-DATE-R REDEFINES QUOH-EFFECTIVE-DATE.
               10  QUOH-YYYY  PIC 9(4).
               10  QUOH-MM    PIC 99.
               10  QUOH-DD    PIC 99.
           05  QUOH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOH-FILLER          PIC X(30).
