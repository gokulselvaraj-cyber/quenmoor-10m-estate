      * ==================================================================
      * COPYBOOK : SETS07UR - GULF1STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS07UR.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(12).
           05  SETS-CARGO-CLASS           PIC X(4).
           05  SETS-PRIORITY              PIC S9(9) COMP.
           05  SETS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETS-PORT-OF-LOADING       PIC X(5).
           05  SETS-LIEN-FLAG             PIC X.
           05  SETS-CREATED-BY            PIC X(12).
           05  SETS-BROKER-REF            PIC X(14).
           05  SETS-FILLER          PIC X(19).
