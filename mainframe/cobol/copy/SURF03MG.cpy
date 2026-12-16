      * ==================================================================
      * COPYBOOK : SURF03MG - GULF FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF03MG.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(12).
           05  SURF-LIEN-FLAG             PIC X.
           05  SURF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURF-CURRENCY-CODE         PIC X(3).
           05  SURF-LINE-COUNT            PIC S9(9) COMP.
           05  SURF-INSURED-NAME          PIC X(60).
           05  SURF-CARGO-CLASS           PIC X(4).
           05  SURF-PERIL-CODE            PIC X(4).
           05  SURF-FILLER          PIC X(32).
