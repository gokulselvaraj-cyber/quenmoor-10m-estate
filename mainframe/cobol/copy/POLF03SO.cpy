      * ==================================================================
      * COPYBOOK : POLF03SO - GULF FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF03SO.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(16).
           05  POLF-EXPIRY-DATE           PIC 9(8).
           05  POLF-EXPIRY-DATE-R REDEFINES POLF-EXPIRY-DATE.
               10  POLF-YYYY  PIC 9(4).
               10  POLF-MM    PIC 99.
               10  POLF-DD    PIC 99.
           05  POLF-SURVEYOR-REF          PIC X(12).
           05  POLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLF-CARGO-CLASS           PIC X(4).
           05  POLF-LINE-COUNT            PIC S9(9) COMP.
           05  POLF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLF-EFFECTIVE-DATE        PIC 9(8).
           05  POLF-EFFECTIVE-DATE-R REDEFINES POLF-EFFECTIVE-DATE.
               10  POLF-YYYY  PIC 9(4).
               10  POLF-MM    PIC 99.
               10  POLF-DD    PIC 99.
           05  POLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLF-FILLER          PIC X(16).
