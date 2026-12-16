      * ==================================================================
      * COPYBOOK : EXPH07ZX - GULF1HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH07ZX.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(16).
           05  EXPH-UPDATED-TS            PIC X(26).
           05  EXPH-CURRENCY-CODE         PIC X(3).
           05  EXPH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPH-PORT-OF-LOADING       PIC X(5).
           05  EXPH-REMARKS               PIC X(120).
           05  EXPH-CONTACT-EMAIL         PIC X(80).
           05  EXPH-SETTLEMENT-DATE       PIC 9(8).
           05  EXPH-SETTLEMENT-DATE-R REDEFINES EXPH-SETTLEMENT-DATE.
               10  EXPH-YYYY  PIC 9(4).
               10  EXPH-MM    PIC 99.
               10  EXPH-DD    PIC 99.
           05  EXPH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPH-FILLER          PIC X(37).
