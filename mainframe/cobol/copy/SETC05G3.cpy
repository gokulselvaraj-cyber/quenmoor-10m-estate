      * ==================================================================
      * COPYBOOK : SETC05G3 - EMEA1CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC05G3.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(12).
           05  SETC-CURRENCY-CODE         PIC X(3).
           05  SETC-BROKER-REF            PIC X(14).
           05  SETC-PERIL-CODE            PIC X(4).
           05  SETC-EFFECTIVE-DATE        PIC 9(8).
           05  SETC-EFFECTIVE-DATE-R REDEFINES SETC-EFFECTIVE-DATE.
               10  SETC-YYYY  PIC 9(4).
               10  SETC-MM    PIC 99.
               10  SETC-DD    PIC 99.
           05  SETC-PRIORITY              PIC S9(9) COMP.
           05  SETC-CONTACT-EMAIL         PIC X(80).
           05  SETC-EXPIRY-DATE           PIC 9(8).
           05  SETC-EXPIRY-DATE-R REDEFINES SETC-EXPIRY-DATE.
               10  SETC-YYYY  PIC 9(4).
               10  SETC-MM    PIC 99.
               10  SETC-DD    PIC 99.
           05  SETC-LINE-COUNT            PIC S9(9) COMP.
           05  SETC-COUNTRY-CODE          PIC X(2).
           05  SETC-FILLER          PIC X(19).
