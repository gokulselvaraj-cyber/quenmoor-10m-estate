      * ==================================================================
      * COPYBOOK : LIMC05I2 - EMEA1CARGO LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMC05I2.
           05  LIMC-REC-TYPE        PIC X(2).
           05  LIMC-LIMIT-NO              PIC X(12).
           05  LIMC-CARGO-REF             PIC X(16).
           05  LIMC-EXPIRY-DATE           PIC 9(8).
           05  LIMC-EXPIRY-DATE-R REDEFINES LIMC-EXPIRY-DATE.
               10  LIMC-YYYY  PIC 9(4).
               10  LIMC-MM    PIC 99.
               10  LIMC-DD    PIC 99.
           05  LIMC-LINE-COUNT            PIC S9(9) COMP.
           05  LIMC-CURRENCY-CODE         PIC X(3).
           05  LIMC-COUNTRY-CODE          PIC X(2).
           05  LIMC-CANCELLED-FLAG        PIC X.
           05  LIMC-REMARKS               PIC X(120).
           05  LIMC-VESSEL-NAME           PIC X(40).
           05  LIMC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMC-VOYAGE-REF            PIC X(16).
           05  LIMC-FILLER          PIC X(18).
