      * ==================================================================
      * COPYBOOK : CURF07KF - IBERIA1FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF07KF.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(12).
           05  CURF-CURRENCY-CODE         PIC X(3).
           05  CURF-PORT-OF-LOADING       PIC X(5).
           05  CURF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURF-CARGO-CLASS           PIC X(4).
           05  CURF-LINE-COUNT            PIC S9(9) COMP.
           05  CURF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURF-LIEN-FLAG             PIC X.
           05  CURF-FILLER          PIC X(31).
