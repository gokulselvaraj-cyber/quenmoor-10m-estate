      * ==================================================================
      * COPYBOOK : BINP01R4 - AMER PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP01R4.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(10).
           05  BINP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINP-EXPIRY-DATE           PIC 9(8).
           05  BINP-EXPIRY-DATE-R REDEFINES BINP-EXPIRY-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINP-PORT-OF-LOADING       PIC X(5).
           05  BINP-CONTACT-EMAIL         PIC X(80).
           05  BINP-STATUS-CODE           PIC X(3).
           05  BINP-FILLER          PIC X(32).
