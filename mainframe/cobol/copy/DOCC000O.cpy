      * ==================================================================
      * COPYBOOK : DOCC000O - CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC000O.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(12).
           05  DOCC-VOYAGE-REF            PIC X(16).
           05  DOCC-CREATED-BY            PIC X(12).
           05  DOCC-CURRENCY-CODE         PIC X(3).
           05  DOCC-CONTACT-EMAIL         PIC X(80).
           05  DOCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-LINE-COUNT            PIC S9(9) COMP.
           05  DOCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCC-EFFECTIVE-DATE        PIC 9(8).
           05  DOCC-EFFECTIVE-DATE-R REDEFINES DOCC-EFFECTIVE-DATE.
               10  DOCC-YYYY  PIC 9(4).
               10  DOCC-MM    PIC 99.
               10  DOCC-DD    PIC 99.
           05  DOCC-INSURED-NAME          PIC X(60).
           05  DOCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCC-UPDATED-TS            PIC X(26).
           05  DOCC-FILLER          PIC X(16).
