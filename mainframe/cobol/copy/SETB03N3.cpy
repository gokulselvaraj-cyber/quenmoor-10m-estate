      * ==================================================================
      * COPYBOOK : SETB03N3 - GULF BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB03N3.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(12).
           05  SETB-REMARKS               PIC X(120).
           05  SETB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETB-LINE-COUNT            PIC S9(9) COMP.
           05  SETB-CURRENCY-CODE         PIC X(3).
           05  SETB-LIEN-FLAG             PIC X.
           05  SETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETB-PORT-OF-DISCHARGE     PIC X(5).
           05  SETB-FILLER          PIC X(31).
