      * ==================================================================
      * COPYBOOK : SETS07AR - IBERIA1STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS07AR.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(12).
           05  SETS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETS-QUANTITY              PIC S9(9) COMP.
           05  SETS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETS-REMARKS               PIC X(120).
           05  SETS-APPROVED-FLAG         PIC X.
           05  SETS-TREATY-REF            PIC X(12).
           05  SETS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETS-VOYAGE-REF            PIC X(16).
           05  SETS-LINE-COUNT            PIC S9(9) COMP.
           05  SETS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETS-FILLER          PIC X(19).
