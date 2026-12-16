      * ==================================================================
      * COPYBOOK : LEDO075D - NORDIC1OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO075D.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(16).
           05  LEDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDO-VOYAGE-REF            PIC X(16).
           05  LEDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDO-REMARKS               PIC X(120).
           05  LEDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDO-PRIORITY              PIC S9(9) COMP.
           05  LEDO-CURRENCY-CODE         PIC X(3).
           05  LEDO-TREATY-REF            PIC X(12).
           05  LEDO-LINE-COUNT            PIC S9(9) COMP.
           05  LEDO-FILLER          PIC X(17).
