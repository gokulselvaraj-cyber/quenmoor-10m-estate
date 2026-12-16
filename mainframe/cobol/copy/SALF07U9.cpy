      * ==================================================================
      * COPYBOOK : SALF07U9 - GULF1FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF07U9.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(16).
           05  SALF-CURRENCY-CODE         PIC X(3).
           05  SALF-CARGO-CLASS           PIC X(4).
           05  SALF-EXPIRY-DATE           PIC 9(8).
           05  SALF-EXPIRY-DATE-R REDEFINES SALF-EXPIRY-DATE.
               10  SALF-YYYY  PIC 9(4).
               10  SALF-MM    PIC 99.
               10  SALF-DD    PIC 99.
           05  SALF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALF-PORT-OF-LOADING       PIC X(5).
           05  SALF-SURVEYOR-REF          PIC X(12).
           05  SALF-CONTACT-EMAIL         PIC X(80).
           05  SALF-PORT-OF-DISCHARGE     PIC X(5).
           05  SALF-INSURED-NAME          PIC X(60).
           05  SALF-EFFECTIVE-DATE        PIC 9(8).
           05  SALF-EFFECTIVE-DATE-R REDEFINES SALF-EFFECTIVE-DATE.
               10  SALF-YYYY  PIC 9(4).
               10  SALF-MM    PIC 99.
               10  SALF-DD    PIC 99.
           05  SALF-REMARKS               PIC X(120).
           05  SALF-FILLER          PIC X(25).
