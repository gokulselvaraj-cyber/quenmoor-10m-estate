      * ==================================================================
      * COPYBOOK : EXCH03U3 - GULF HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH03U3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-CANCELLED-FLAG        PIC X.
           05  EXCH-REMARKS               PIC X(120).
           05  EXCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCH-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCH-VESSEL-NAME           PIC X(40).
           05  EXCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-APPROVED-FLAG         PIC X.
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(19).
