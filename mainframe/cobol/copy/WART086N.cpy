      * ==================================================================
      * COPYBOOK : WART086N - GULF1TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART086N.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(10).
           05  WART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WART-LINE-COUNT            PIC S9(9) COMP.
           05  WART-EFFECTIVE-DATE        PIC 9(8).
           05  WART-EFFECTIVE-DATE-R REDEFINES WART-EFFECTIVE-DATE.
               10  WART-YYYY  PIC 9(4).
               10  WART-MM    PIC 99.
               10  WART-DD    PIC 99.
           05  WART-TREATY-REF            PIC X(12).
           05  WART-CURRENCY-CODE         PIC X(3).
           05  WART-SETTLEMENT-DATE       PIC 9(8).
           05  WART-SETTLEMENT-DATE-R REDEFINES WART-SETTLEMENT-DATE.
               10  WART-YYYY  PIC 9(4).
               10  WART-MM    PIC 99.
               10  WART-DD    PIC 99.
           05  WART-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WART-PERIL-CODE            PIC X(4).
           05  WART-PORT-OF-LOADING       PIC X(5).
           05  WART-FILLER          PIC X(39).
