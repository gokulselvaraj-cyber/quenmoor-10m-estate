      * ==================================================================
      * COPYBOOK : LINO081U - GULF1OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO081U.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(16).
           05  LINO-EFFECTIVE-DATE        PIC 9(8).
           05  LINO-EFFECTIVE-DATE-R REDEFINES LINO-EFFECTIVE-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINO-CURRENCY-CODE         PIC X(3).
           05  LINO-CREATED-TS            PIC X(26).
           05  LINO-SETTLEMENT-DATE       PIC 9(8).
           05  LINO-SETTLEMENT-DATE-R REDEFINES LINO-SETTLEMENT-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-QUANTITY              PIC S9(9) COMP.
           05  LINO-PORT-OF-LOADING       PIC X(5).
           05  LINO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINO-COUNTRY-CODE          PIC X(2).
           05  LINO-EXPIRY-DATE           PIC 9(8).
           05  LINO-EXPIRY-DATE-R REDEFINES LINO-EXPIRY-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-LINE-COUNT            PIC S9(9) COMP.
           05  LINO-FILLER          PIC X(34).
