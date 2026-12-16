      * ==================================================================
      * COPYBOOK : ALLS033M - IBERIA STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS033M.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(10).
           05  ALLS-PORT-OF-LOADING       PIC X(5).
           05  ALLS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLS-VESSEL-NAME           PIC X(40).
           05  ALLS-CURRENCY-CODE         PIC X(3).
           05  ALLS-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLS-INSURED-NAME          PIC X(60).
           05  ALLS-APPROVED-FLAG         PIC X.
           05  ALLS-FILLER          PIC X(26).
