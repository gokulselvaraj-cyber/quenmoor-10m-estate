      * ==================================================================
      * COPYBOOK : HOLI02FN - NORDIC INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI02FN.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(10).
           05  HOLI-LINE-COUNT            PIC S9(9) COMP.
           05  HOLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLI-CARGO-CLASS           PIC X(4).
           05  HOLI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLI-VOYAGE-REF            PIC X(16).
           05  HOLI-CONTACT-EMAIL         PIC X(80).
           05  HOLI-EFFECTIVE-DATE        PIC 9(8).
           05  HOLI-EFFECTIVE-DATE-R REDEFINES HOLI-EFFECTIVE-DATE.
               10  HOLI-YYYY  PIC 9(4).
               10  HOLI-MM    PIC 99.
               10  HOLI-DD    PIC 99.
           05  HOLI-CREATED-TS            PIC X(26).
           05  HOLI-FILLER          PIC X(27).
