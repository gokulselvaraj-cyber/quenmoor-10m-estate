      * ==================================================================
      * COPYBOOK : LEDP06BD - AMER1PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP06BD.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(12).
           05  LEDP-REMARKS               PIC X(120).
           05  LEDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDP-APPROVED-FLAG         PIC X.
           05  LEDP-PERIL-CODE            PIC X(4).
           05  LEDP-VESSEL-NAME           PIC X(40).
           05  LEDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDP-PRIORITY              PIC S9(9) COMP.
           05  LEDP-FILLER          PIC X(17).
