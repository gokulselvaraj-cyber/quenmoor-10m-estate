      * ==================================================================
      * COPYBOOK : SETS002R - STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS002R.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(16).
           05  SETS-COUNTRY-CODE          PIC X(2).
           05  SETS-LINE-COUNT            PIC S9(9) COMP.
           05  SETS-INSURED-NAME          PIC X(60).
           05  SETS-VESSEL-NAME           PIC X(40).
           05  SETS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETS-CARGO-CLASS           PIC X(4).
           05  SETS-QUANTITY              PIC S9(9) COMP.
           05  SETS-PORT-OF-LOADING       PIC X(5).
           05  SETS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETS-TREATY-REF            PIC X(12).
           05  SETS-FILLER          PIC X(19).
