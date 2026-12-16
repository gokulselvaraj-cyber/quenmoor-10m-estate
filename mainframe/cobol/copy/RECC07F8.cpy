      * ==================================================================
      * COPYBOOK : RECC07F8 - IBERIA1CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC07F8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(16).
           05  RECC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECC-LIEN-FLAG             PIC X.
           05  RECC-STATUS-CODE           PIC X(3).
           05  RECC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECC-INSURED-NAME          PIC X(60).
           05  RECC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECC-CANCELLED-FLAG        PIC X.
           05  RECC-FILLER          PIC X(36).
