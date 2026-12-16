      * ==================================================================
      * COPYBOOK : QUOT04OE - LEVANT TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT04OE.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(12).
           05  QUOT-QUANTITY              PIC S9(9) COMP.
           05  QUOT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOT-INSURED-NAME          PIC X(60).
           05  QUOT-CURRENCY-CODE         PIC X(3).
           05  QUOT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOT-REMARKS               PIC X(120).
           05  QUOT-FILLER          PIC X(30).
