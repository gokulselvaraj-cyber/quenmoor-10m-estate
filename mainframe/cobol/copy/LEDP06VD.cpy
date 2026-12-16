      * ==================================================================
      * COPYBOOK : LEDP06VD - NORDIC1PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP06VD.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(10).
           05  LEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDP-VOYAGE-REF            PIC X(16).
           05  LEDP-CURRENCY-CODE         PIC X(3).
           05  LEDP-SURVEYOR-REF          PIC X(12).
           05  LEDP-PERIL-CODE            PIC X(4).
           05  LEDP-TREATY-REF            PIC X(12).
           05  LEDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDP-FILLER          PIC X(17).
