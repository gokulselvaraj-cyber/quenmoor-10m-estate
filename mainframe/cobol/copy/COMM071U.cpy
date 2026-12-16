      * ==================================================================
      * COPYBOOK : COMM071U - NORDIC1MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM071U.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(12).
           05  COMM-PRIORITY              PIC S9(9) COMP.
           05  COMM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMM-CURRENCY-CODE         PIC X(3).
           05  COMM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMM-UPDATED-TS            PIC X(26).
           05  COMM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMM-FILLER          PIC X(34).
