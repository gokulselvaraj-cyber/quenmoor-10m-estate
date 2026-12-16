      * ==================================================================
      * COPYBOOK : SETS052R - EMEA1STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS052R.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(12).
           05  SETS-INSURED-NAME          PIC X(60).
           05  SETS-LINE-COUNT            PIC S9(9) COMP.
           05  SETS-STATUS-CODE           PIC X(3).
           05  SETS-CARGO-CLASS           PIC X(4).
           05  SETS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETS-VOYAGE-REF            PIC X(16).
           05  SETS-QUANTITY              PIC S9(9) COMP.
           05  SETS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETS-LIEN-FLAG             PIC X.
           05  SETS-FILLER          PIC X(19).
