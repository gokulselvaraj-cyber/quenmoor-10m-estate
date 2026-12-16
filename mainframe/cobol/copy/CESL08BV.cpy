      * ==================================================================
      * COPYBOOK : CESL08BV - GULF1LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL08BV.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(16).
           05  CESL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESL-PERIL-CODE            PIC X(4).
           05  CESL-APPROVED-FLAG         PIC X.
           05  CESL-CURRENCY-CODE         PIC X(3).
           05  CESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-FILLER          PIC X(35).
