      * ==================================================================
      * COPYBOOK : CLAM06I6 - AMER1MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM06I6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(12).
           05  CLAM-EFFECTIVE-DATE        PIC 9(8).
           05  CLAM-EFFECTIVE-DATE-R REDEFINES CLAM-EFFECTIVE-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-CANCELLED-FLAG        PIC X.
           05  CLAM-PORT-OF-LOADING       PIC X(5).
           05  CLAM-LINE-COUNT            PIC S9(9) COMP.
           05  CLAM-SETTLEMENT-DATE       PIC 9(8).
           05  CLAM-SETTLEMENT-DATE-R REDEFINES CLAM-SETTLEMENT-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-APPROVED-FLAG         PIC X.
           05  CLAM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(22).
