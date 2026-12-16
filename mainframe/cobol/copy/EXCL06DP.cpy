      * ==================================================================
      * COPYBOOK : EXCL06DP - AMER1LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL06DP.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(12).
           05  EXCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCL-STATUS-CODE           PIC X(3).
           05  EXCL-PERIL-CODE            PIC X(4).
           05  EXCL-QUANTITY              PIC S9(9) COMP.
           05  EXCL-APPROVED-FLAG         PIC X.
           05  EXCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCL-PRIORITY              PIC S9(9) COMP.
           05  EXCL-CURRENCY-CODE         PIC X(3).
           05  EXCL-FILLER          PIC X(29).
