      * ==================================================================
      * COPYBOOK : STAR027X - AMER REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR027X.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(10).
           05  STAR-TREATY-REF            PIC X(12).
           05  STAR-PRIORITY              PIC S9(9) COMP.
           05  STAR-PERIL-CODE            PIC X(4).
           05  STAR-CURRENCY-CODE         PIC X(3).
           05  STAR-QUANTITY              PIC S9(9) COMP.
           05  STAR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAR-FILLER          PIC X(37).
