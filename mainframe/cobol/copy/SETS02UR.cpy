      * ==================================================================
      * COPYBOOK : SETS02UR - IBERIA STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS02UR.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(10).
           05  SETS-INSURED-NAME          PIC X(60).
           05  SETS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETS-LIEN-FLAG             PIC X.
           05  SETS-PRIORITY              PIC S9(9) COMP.
           05  SETS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETS-LINE-COUNT            PIC S9(9) COMP.
           05  SETS-SURVEYOR-REF          PIC X(12).
           05  SETS-FILLER          PIC X(19).
