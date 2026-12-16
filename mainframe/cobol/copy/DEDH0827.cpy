      * ==================================================================
      * COPYBOOK : DEDH0827 - GULF1HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH0827.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(10).
           05  DEDH-PORT-OF-LOADING       PIC X(5).
           05  DEDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDH-EFFECTIVE-DATE        PIC 9(8).
           05  DEDH-EFFECTIVE-DATE-R REDEFINES DEDH-EFFECTIVE-DATE.
               10  DEDH-YYYY  PIC 9(4).
               10  DEDH-MM    PIC 99.
               10  DEDH-DD    PIC 99.
           05  DEDH-LIEN-FLAG             PIC X.
           05  DEDH-QUANTITY              PIC S9(9) COMP.
           05  DEDH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDH-LINE-COUNT            PIC S9(9) COMP.
           05  DEDH-CARGO-CLASS           PIC X(4).
           05  DEDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDH-FILLER          PIC X(23).
