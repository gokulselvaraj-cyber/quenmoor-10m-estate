      * ==================================================================
      * COPYBOOK : DEDP06KV - AMER1PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP06KV.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(12).
           05  DEDP-QUANTITY              PIC S9(9) COMP.
           05  DEDP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDP-PORT-OF-LOADING       PIC X(5).
           05  DEDP-TREATY-REF            PIC X(12).
           05  DEDP-EXPIRY-DATE           PIC 9(8).
           05  DEDP-EXPIRY-DATE-R REDEFINES DEDP-EXPIRY-DATE.
               10  DEDP-YYYY  PIC 9(4).
               10  DEDP-MM    PIC 99.
               10  DEDP-DD    PIC 99.
           05  DEDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDP-CURRENCY-CODE         PIC X(3).
           05  DEDP-FILLER          PIC X(23).
