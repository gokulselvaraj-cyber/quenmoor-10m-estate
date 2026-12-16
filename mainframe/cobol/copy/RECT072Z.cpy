      * ==================================================================
      * COPYBOOK : RECT072Z - NORDIC1TRANSIT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT072Z.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECONCILIATION-NO     PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-EXPIRY-DATE           PIC 9(8).
           05  RECT-EXPIRY-DATE-R REDEFINES RECT-EXPIRY-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-QUANTITY              PIC S9(9) COMP.
           05  RECT-LINE-COUNT            PIC S9(9) COMP.
           05  RECT-PORT-OF-DISCHARGE     PIC X(5).
           05  RECT-CONTACT-EMAIL         PIC X(80).
           05  RECT-EFFECTIVE-DATE        PIC 9(8).
           05  RECT-EFFECTIVE-DATE-R REDEFINES RECT-EFFECTIVE-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-CANCELLED-FLAG        PIC X.
           05  RECT-SETTLEMENT-DATE       PIC 9(8).
           05  RECT-SETTLEMENT-DATE-R REDEFINES RECT-SETTLEMENT-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECT-FILLER          PIC X(27).
