      * ==================================================================
      * COPYBOOK : LIMP03IE - GULF PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP03IE.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(10).
           05  LIMP-EXPIRY-DATE           PIC 9(8).
           05  LIMP-EXPIRY-DATE-R REDEFINES LIMP-EXPIRY-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMP-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMP-SURVEYOR-REF          PIC X(12).
           05  LIMP-VOYAGE-REF            PIC X(16).
           05  LIMP-FILLER          PIC X(30).
