      * ==================================================================
      * COPYBOOK : STAB04HL - LEVANT BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB04HL.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(10).
           05  STAB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAB-SURVEYOR-REF          PIC X(12).
           05  STAB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAB-CREATED-BY            PIC X(12).
           05  STAB-EXPIRY-DATE           PIC 9(8).
           05  STAB-EXPIRY-DATE-R REDEFINES STAB-EXPIRY-DATE.
               10  STAB-YYYY  PIC 9(4).
               10  STAB-MM    PIC 99.
               10  STAB-DD    PIC 99.
           05  STAB-PORT-OF-LOADING       PIC X(5).
           05  STAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAB-CARGO-CLASS           PIC X(4).
           05  STAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAB-FILLER          PIC X(25).
