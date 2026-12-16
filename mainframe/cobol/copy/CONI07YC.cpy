      * ==================================================================
      * COPYBOOK : CONI07YC - GULF1INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI07YC.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(10).
           05  CONI-CURRENCY-CODE         PIC X(3).
           05  CONI-TREATY-REF            PIC X(12).
           05  CONI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-LINE-COUNT            PIC S9(9) COMP.
           05  CONI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONI-EXPIRY-DATE           PIC 9(8).
           05  CONI-EXPIRY-DATE-R REDEFINES CONI-EXPIRY-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-CREATED-TS            PIC X(26).
           05  CONI-PORT-OF-DISCHARGE     PIC X(5).
           05  CONI-EFFECTIVE-DATE        PIC 9(8).
           05  CONI-EFFECTIVE-DATE-R REDEFINES CONI-EFFECTIVE-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-FILLER          PIC X(28).
