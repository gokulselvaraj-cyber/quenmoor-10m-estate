      * ==================================================================
      * COPYBOOK : CLAM04A6 - BALTIC MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM04A6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(16).
           05  CLAM-STATUS-CODE           PIC X(3).
           05  CLAM-CREATED-BY            PIC X(12).
           05  CLAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-CARGO-CLASS           PIC X(4).
           05  CLAM-SETTLEMENT-DATE       PIC 9(8).
           05  CLAM-SETTLEMENT-DATE-R REDEFINES CLAM-SETTLEMENT-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-INSURED-NAME          PIC X(60).
           05  CLAM-PORT-OF-LOADING       PIC X(5).
           05  CLAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAM-CURRENCY-CODE         PIC X(3).
           05  CLAM-PERIL-CODE            PIC X(4).
           05  CLAM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAM-PRIORITY              PIC S9(9) COMP.
           05  CLAM-FILLER          PIC X(22).
