      * ==================================================================
      * COPYBOOK : LINT05N6 - APAC1TRANSIT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINT05N6.
           05  LINT-REC-TYPE        PIC X(2).
           05  LINT-LINESLIP-NO           PIC X(12).
           05  LINT-TRANSIT-REF           PIC X(12).
           05  LINT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINT-CURRENCY-CODE         PIC X(3).
           05  LINT-QUANTITY              PIC S9(9) COMP.
           05  LINT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINT-APPROVED-FLAG         PIC X.
           05  LINT-PERIL-CODE            PIC X(4).
           05  LINT-PORT-OF-DISCHARGE     PIC X(5).
           05  LINT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINT-INSURED-NAME          PIC X(60).
           05  LINT-EFFECTIVE-DATE        PIC 9(8).
           05  LINT-EFFECTIVE-DATE-R REDEFINES LINT-EFFECTIVE-DATE.
               10  LINT-YYYY  PIC 9(4).
               10  LINT-MM    PIC 99.
               10  LINT-DD    PIC 99.
           05  LINT-PRIORITY              PIC S9(9) COMP.
           05  LINT-FILLER          PIC X(34).
