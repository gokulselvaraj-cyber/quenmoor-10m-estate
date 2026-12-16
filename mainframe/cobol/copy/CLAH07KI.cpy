      * ==================================================================
      * COPYBOOK : CLAH07KI - IBERIA1HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH07KI.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAH-LIEN-FLAG             PIC X.
           05  CLAH-CARGO-CLASS           PIC X(4).
           05  CLAH-SETTLEMENT-DATE       PIC 9(8).
           05  CLAH-SETTLEMENT-DATE-R REDEFINES CLAH-SETTLEMENT-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-APPROVED-FLAG         PIC X.
           05  CLAH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAH-STATUS-CODE           PIC X(3).
           05  CLAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAH-FILLER          PIC X(34).
