      * ==================================================================
      * COPYBOOK : ENDI088T - GULF1INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI088T.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(10).
           05  ENDI-EFFECTIVE-DATE        PIC 9(8).
           05  ENDI-EFFECTIVE-DATE-R REDEFINES ENDI-EFFECTIVE-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-VOYAGE-REF            PIC X(16).
           05  ENDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDI-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDI-EXPIRY-DATE           PIC 9(8).
           05  ENDI-EXPIRY-DATE-R REDEFINES ENDI-EXPIRY-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-CURRENCY-CODE         PIC X(3).
           05  ENDI-PORT-OF-LOADING       PIC X(5).
           05  ENDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDI-FILLER          PIC X(21).
