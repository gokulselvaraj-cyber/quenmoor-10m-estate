      * ==================================================================
      * COPYBOOK : CLAM07M6 - IBERIA1MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM07M6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-PERIL-CODE            PIC X(4).
           05  CLAM-CURRENCY-CODE         PIC X(3).
           05  CLAM-SETTLEMENT-DATE       PIC 9(8).
           05  CLAM-SETTLEMENT-DATE-R REDEFINES CLAM-SETTLEMENT-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-QUANTITY              PIC S9(9) COMP.
           05  CLAM-REMARKS               PIC X(120).
           05  CLAM-INSURED-NAME          PIC X(60).
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-LINE-COUNT            PIC S9(9) COMP.
           05  CLAM-UPDATED-TS            PIC X(26).
           05  CLAM-FILLER          PIC X(22).
