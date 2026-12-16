      * ==================================================================
      * COPYBOOK : SALF01Q9 - AMER FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF01Q9.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(16).
           05  SALF-REMARKS               PIC X(120).
           05  SALF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALF-LINE-COUNT            PIC S9(9) COMP.
           05  SALF-VESSEL-NAME           PIC X(40).
           05  SALF-EXPIRY-DATE           PIC 9(8).
           05  SALF-EXPIRY-DATE-R REDEFINES SALF-EXPIRY-DATE.
               10  SALF-YYYY  PIC 9(4).
               10  SALF-MM    PIC 99.
               10  SALF-DD    PIC 99.
           05  SALF-BROKER-REF            PIC X(14).
           05  SALF-CURRENCY-CODE         PIC X(3).
           05  SALF-FILLER          PIC X(25).
