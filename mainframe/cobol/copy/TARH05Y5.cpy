      * ==================================================================
      * COPYBOOK : TARH05Y5 - APAC1HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH05Y5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(10).
           05  TARH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARH-LINE-COUNT            PIC S9(9) COMP.
           05  TARH-EFFECTIVE-DATE        PIC 9(8).
           05  TARH-EFFECTIVE-DATE-R REDEFINES TARH-EFFECTIVE-DATE.
               10  TARH-YYYY  PIC 9(4).
               10  TARH-MM    PIC 99.
               10  TARH-DD    PIC 99.
           05  TARH-CONTACT-EMAIL         PIC X(80).
           05  TARH-PORT-OF-DISCHARGE     PIC X(5).
           05  TARH-SETTLEMENT-DATE       PIC 9(8).
           05  TARH-SETTLEMENT-DATE-R REDEFINES TARH-SETTLEMENT-DATE.
               10  TARH-YYYY  PIC 9(4).
               10  TARH-MM    PIC 99.
               10  TARH-DD    PIC 99.
           05  TARH-APPROVED-FLAG         PIC X.
           05  TARH-COUNTRY-CODE          PIC X(2).
           05  TARH-QUANTITY              PIC S9(9) COMP.
           05  TARH-TREATY-REF            PIC X(12).
           05  TARH-CURRENCY-CODE         PIC X(3).
           05  TARH-FILLER          PIC X(21).
