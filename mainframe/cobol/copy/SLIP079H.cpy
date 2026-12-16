      * ==================================================================
      * COPYBOOK : SLIP079H - IBERIA1PROJECT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIP079H.
           05  SLIP-REC-TYPE        PIC X(2).
           05  SLIP-SLIP-NO               PIC X(12).
           05  SLIP-PROJECT-REF           PIC X(16).
           05  SLIP-CURRENCY-CODE         PIC X(3).
           05  SLIP-REMARKS               PIC X(120).
           05  SLIP-CREATED-TS            PIC X(26).
           05  SLIP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIP-QUANTITY              PIC S9(9) COMP.
           05  SLIP-LIEN-FLAG             PIC X.
           05  SLIP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIP-FILLER          PIC X(21).
