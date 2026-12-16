      * ==================================================================
      * COPYBOOK : SETB0473 - BALTIC BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB0473.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(12).
           05  SETB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETB-REMARKS               PIC X(120).
           05  SETB-STATUS-CODE           PIC X(3).
           05  SETB-PRIORITY              PIC S9(9) COMP.
           05  SETB-CREATED-BY            PIC X(12).
           05  SETB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETB-CONTACT-EMAIL         PIC X(80).
           05  SETB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETB-PERIL-CODE            PIC X(4).
           05  SETB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETB-CREATED-TS            PIC X(26).
           05  SETB-FILLER          PIC X(31).
