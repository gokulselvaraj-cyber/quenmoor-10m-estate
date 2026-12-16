      * ==================================================================
      * COPYBOOK : CLAM01PP - AMER MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM01PP.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-CREATED-TS            PIC X(26).
           05  CLAM-SURVEYOR-REF          PIC X(12).
           05  CLAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAM-CURRENCY-CODE         PIC X(3).
           05  CLAM-LIEN-FLAG             PIC X.
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-EFFECTIVE-DATE        PIC 9(8).
           05  CLAM-EFFECTIVE-DATE-R REDEFINES CLAM-EFFECTIVE-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-SETTLEMENT-DATE       PIC 9(8).
           05  CLAM-SETTLEMENT-DATE-R REDEFINES CLAM-SETTLEMENT-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-FILLER          PIC X(29).
