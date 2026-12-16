      * ==================================================================
      * COPYBOOK : MANL05VZ - APAC1LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL05VZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(10).
           05  MANL-EXPIRY-DATE           PIC 9(8).
           05  MANL-EXPIRY-DATE-R REDEFINES MANL-EXPIRY-DATE.
               10  MANL-YYYY  PIC 9(4).
               10  MANL-MM    PIC 99.
               10  MANL-DD    PIC 99.
           05  MANL-TREATY-REF            PIC X(12).
           05  MANL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANL-QUANTITY              PIC S9(9) COMP.
           05  MANL-EFFECTIVE-DATE        PIC 9(8).
           05  MANL-EFFECTIVE-DATE-R REDEFINES MANL-EFFECTIVE-DATE.
               10  MANL-YYYY  PIC 9(4).
               10  MANL-MM    PIC 99.
               10  MANL-DD    PIC 99.
           05  MANL-SETTLEMENT-DATE       PIC 9(8).
           05  MANL-SETTLEMENT-DATE-R REDEFINES MANL-SETTLEMENT-DATE.
               10  MANL-YYYY  PIC 9(4).
               10  MANL-MM    PIC 99.
               10  MANL-DD    PIC 99.
           05  MANL-COUNTRY-CODE          PIC X(2).
           05  MANL-FILLER          PIC X(39).
