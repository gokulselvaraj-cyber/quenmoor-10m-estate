      * ==================================================================
      * COPYBOOK : LINL05LI - APAC1LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL05LI.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(16).
           05  LINL-CARGO-CLASS           PIC X(4).
           05  LINL-PRIORITY              PIC S9(9) COMP.
           05  LINL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINL-PERIL-CODE            PIC X(4).
           05  LINL-PORT-OF-LOADING       PIC X(5).
           05  LINL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINL-EXPIRY-DATE           PIC 9(8).
           05  LINL-EXPIRY-DATE-R REDEFINES LINL-EXPIRY-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-FILLER          PIC X(22).
