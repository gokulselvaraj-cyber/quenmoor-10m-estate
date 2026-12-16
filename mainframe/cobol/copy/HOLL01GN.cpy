      * ==================================================================
      * COPYBOOK : HOLL01GN - APAC LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL01GN.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(16).
           05  HOLL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLL-LINE-COUNT            PIC S9(9) COMP.
           05  HOLL-VOYAGE-REF            PIC X(16).
           05  HOLL-PRIORITY              PIC S9(9) COMP.
           05  HOLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLL-UPDATED-TS            PIC X(26).
           05  HOLL-EFFECTIVE-DATE        PIC 9(8).
           05  HOLL-EFFECTIVE-DATE-R REDEFINES HOLL-EFFECTIVE-DATE.
               10  HOLL-YYYY  PIC 9(4).
               10  HOLL-MM    PIC 99.
               10  HOLL-DD    PIC 99.
           05  HOLL-CONTACT-EMAIL         PIC X(80).
           05  HOLL-FILLER          PIC X(39).
