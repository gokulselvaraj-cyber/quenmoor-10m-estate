      * ==================================================================
      * COPYBOOK : CLAM04U6 - LEVANT MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM04U6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-CURRENCY-CODE         PIC X(3).
           05  CLAM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAM-QUANTITY              PIC S9(9) COMP.
           05  CLAM-EFFECTIVE-DATE        PIC 9(8).
           05  CLAM-EFFECTIVE-DATE-R REDEFINES CLAM-EFFECTIVE-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-EXPIRY-DATE           PIC 9(8).
           05  CLAM-EXPIRY-DATE-R REDEFINES CLAM-EXPIRY-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(22).
