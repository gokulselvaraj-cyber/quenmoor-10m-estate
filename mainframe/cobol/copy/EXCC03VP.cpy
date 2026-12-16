      * ==================================================================
      * COPYBOOK : EXCC03VP - GULF CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC03VP.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(12).
           05  EXCC-SETTLEMENT-DATE       PIC 9(8).
           05  EXCC-SETTLEMENT-DATE-R REDEFINES EXCC-SETTLEMENT-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-APPROVED-FLAG         PIC X.
           05  EXCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-EFFECTIVE-DATE        PIC 9(8).
           05  EXCC-EFFECTIVE-DATE-R REDEFINES EXCC-EFFECTIVE-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-CURRENCY-CODE         PIC X(3).
           05  EXCC-LINE-COUNT            PIC S9(9) COMP.
           05  EXCC-PERIL-CODE            PIC X(4).
           05  EXCC-PRIORITY              PIC S9(9) COMP.
           05  EXCC-COUNTRY-CODE          PIC X(2).
           05  EXCC-QUANTITY              PIC S9(9) COMP.
           05  EXCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCC-CONTACT-EMAIL         PIC X(80).
           05  EXCC-FILLER          PIC X(29).
