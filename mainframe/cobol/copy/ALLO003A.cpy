      * ==================================================================
      * COPYBOOK : ALLO003A - OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO003A.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(12).
           05  ALLO-REMARKS               PIC X(120).
           05  ALLO-LIEN-FLAG             PIC X.
           05  ALLO-BROKER-REF            PIC X(14).
           05  ALLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLO-APPROVED-FLAG         PIC X.
           05  ALLO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLO-CURRENCY-CODE         PIC X(3).
           05  ALLO-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLO-INSURED-NAME          PIC X(60).
           05  ALLO-STATUS-CODE           PIC X(3).
           05  ALLO-FILLER          PIC X(38).
