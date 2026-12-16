      * ==================================================================
      * COPYBOOK : VOYH03E0 - GULF HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH03E0.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(10).
           05  VOYH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYH-CANCELLED-FLAG        PIC X.
           05  VOYH-EFFECTIVE-DATE        PIC 9(8).
           05  VOYH-EFFECTIVE-DATE-R REDEFINES VOYH-EFFECTIVE-DATE.
               10  VOYH-YYYY  PIC 9(4).
               10  VOYH-MM    PIC 99.
               10  VOYH-DD    PIC 99.
           05  VOYH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYH-LINE-COUNT            PIC S9(9) COMP.
           05  VOYH-CARGO-CLASS           PIC X(4).
           05  VOYH-FILLER          PIC X(16).
