      * ==================================================================
      * COPYBOOK : TREF07VK - GULF1FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF07VK.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(10).
           05  TREF-CARGO-CLASS           PIC X(4).
           05  TREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREF-INSURED-NAME          PIC X(60).
           05  TREF-QUANTITY              PIC S9(9) COMP.
           05  TREF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREF-EXPIRY-DATE           PIC 9(8).
           05  TREF-EXPIRY-DATE-R REDEFINES TREF-EXPIRY-DATE.
               10  TREF-YYYY  PIC 9(4).
               10  TREF-MM    PIC 99.
               10  TREF-DD    PIC 99.
           05  TREF-PERIL-CODE            PIC X(4).
           05  TREF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREF-CURRENCY-CODE         PIC X(3).
           05  TREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREF-FILLER          PIC X(24).
