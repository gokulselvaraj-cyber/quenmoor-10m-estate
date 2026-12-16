      * ==================================================================
      * COPYBOOK : STAR03VX - GULF REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR03VX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(16).
           05  STAR-STATUS-CODE           PIC X(3).
           05  STAR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAR-QUANTITY              PIC S9(9) COMP.
           05  STAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-PORT-OF-LOADING       PIC X(5).
           05  STAR-LINE-COUNT            PIC S9(9) COMP.
           05  STAR-FILLER          PIC X(37).
