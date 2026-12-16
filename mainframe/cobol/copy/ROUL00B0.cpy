      * ==================================================================
      * COPYBOOK : ROUL00B0 - LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL00B0.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(12).
           05  ROUL-PERIL-CODE            PIC X(4).
           05  ROUL-BROKER-REF            PIC X(14).
           05  ROUL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUL-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUL-CONTACT-EMAIL         PIC X(80).
           05  ROUL-REMARKS               PIC X(120).
           05  ROUL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUL-FILLER          PIC X(28).
