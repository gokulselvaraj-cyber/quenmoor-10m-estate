      * ==================================================================
      * COPYBOOK : DEDP07OV - IBERIA1PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP07OV.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(12).
           05  DEDP-PORT-OF-LOADING       PIC X(5).
           05  DEDP-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDP-VESSEL-NAME           PIC X(40).
           05  DEDP-STATUS-CODE           PIC X(3).
           05  DEDP-CREATED-TS            PIC X(26).
           05  DEDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDP-LINE-COUNT            PIC S9(9) COMP.
           05  DEDP-BROKER-REF            PIC X(14).
           05  DEDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-INSURED-NAME          PIC X(60).
           05  DEDP-FILLER          PIC X(23).
