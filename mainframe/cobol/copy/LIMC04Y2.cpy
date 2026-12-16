      * ==================================================================
      * COPYBOOK : LIMC04Y2 - LEVANT CARGO LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMC04Y2.
           05  LIMC-REC-TYPE        PIC X(2).
           05  LIMC-LIMIT-NO              PIC X(12).
           05  LIMC-CARGO-REF             PIC X(10).
           05  LIMC-VOYAGE-REF            PIC X(16).
           05  LIMC-CANCELLED-FLAG        PIC X.
           05  LIMC-CONTACT-EMAIL         PIC X(80).
           05  LIMC-SURVEYOR-REF          PIC X(12).
           05  LIMC-UPDATED-TS            PIC X(26).
           05  LIMC-CURRENCY-CODE         PIC X(3).
           05  LIMC-LINE-COUNT            PIC S9(9) COMP.
           05  LIMC-CREATED-BY            PIC X(12).
           05  LIMC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMC-EXPIRY-DATE           PIC 9(8).
           05  LIMC-EXPIRY-DATE-R REDEFINES LIMC-EXPIRY-DATE.
               10  LIMC-YYYY  PIC 9(4).
               10  LIMC-MM    PIC 99.
               10  LIMC-DD    PIC 99.
           05  LIMC-FILLER          PIC X(18).
