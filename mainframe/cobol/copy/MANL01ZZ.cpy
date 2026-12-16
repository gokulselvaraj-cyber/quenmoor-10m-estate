      * ==================================================================
      * COPYBOOK : MANL01ZZ - AMER LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL01ZZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(10).
           05  MANL-TREATY-REF            PIC X(12).
           05  MANL-CURRENCY-CODE         PIC X(3).
           05  MANL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANL-CONTACT-EMAIL         PIC X(80).
           05  MANL-COUNTRY-CODE          PIC X(2).
           05  MANL-LINE-COUNT            PIC S9(9) COMP.
           05  MANL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANL-SETTLEMENT-DATE       PIC 9(8).
           05  MANL-SETTLEMENT-DATE-R REDEFINES MANL-SETTLEMENT-DATE.
               10  MANL-YYYY  PIC 9(4).
               10  MANL-MM    PIC 99.
               10  MANL-DD    PIC 99.
           05  MANL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANL-PORT-OF-LOADING       PIC X(5).
           05  MANL-EFFECTIVE-DATE        PIC 9(8).
           05  MANL-EFFECTIVE-DATE-R REDEFINES MANL-EFFECTIVE-DATE.
               10  MANL-YYYY  PIC 9(4).
               10  MANL-MM    PIC 99.
               10  MANL-DD    PIC 99.
           05  MANL-STATUS-CODE           PIC X(3).
           05  MANL-FILLER          PIC X(39).
