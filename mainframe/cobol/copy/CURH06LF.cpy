      * ==================================================================
      * COPYBOOK : CURH06LF - AMER1HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH06LF.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(16).
           05  CURH-EXPIRY-DATE           PIC 9(8).
           05  CURH-EXPIRY-DATE-R REDEFINES CURH-EXPIRY-DATE.
               10  CURH-YYYY  PIC 9(4).
               10  CURH-MM    PIC 99.
               10  CURH-DD    PIC 99.
           05  CURH-CURRENCY-CODE         PIC X(3).
           05  CURH-LINE-COUNT            PIC S9(9) COMP.
           05  CURH-CONTACT-EMAIL         PIC X(80).
           05  CURH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURH-FILLER          PIC X(19).
