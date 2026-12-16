      * ==================================================================
      * COPYBOOK : STAB001L - BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB001L.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(16).
           05  STAB-EFFECTIVE-DATE        PIC 9(8).
           05  STAB-EFFECTIVE-DATE-R REDEFINES STAB-EFFECTIVE-DATE.
               10  STAB-YYYY  PIC 9(4).
               10  STAB-MM    PIC 99.
               10  STAB-DD    PIC 99.
           05  STAB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAB-TREATY-REF            PIC X(12).
           05  STAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAB-CANCELLED-FLAG        PIC X.
           05  STAB-CURRENCY-CODE         PIC X(3).
           05  STAB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAB-PORT-OF-DISCHARGE     PIC X(5).
           05  STAB-SURVEYOR-REF          PIC X(12).
           05  STAB-FILLER          PIC X(25).
