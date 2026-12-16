      * ==================================================================
      * COPYBOOK : BINF047G - BALTIC FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF047G.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(12).
           05  BINF-EFFECTIVE-DATE        PIC 9(8).
           05  BINF-EFFECTIVE-DATE-R REDEFINES BINF-EFFECTIVE-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINF-EXPIRY-DATE           PIC 9(8).
           05  BINF-EXPIRY-DATE-R REDEFINES BINF-EXPIRY-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-SURVEYOR-REF          PIC X(12).
           05  BINF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINF-SETTLEMENT-DATE       PIC 9(8).
           05  BINF-SETTLEMENT-DATE-R REDEFINES BINF-SETTLEMENT-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINF-INSURED-NAME          PIC X(60).
           05  BINF-REMARKS               PIC X(120).
           05  BINF-FILLER          PIC X(20).
