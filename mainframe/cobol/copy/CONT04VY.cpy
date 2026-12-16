      * ==================================================================
      * COPYBOOK : CONT04VY - LEVANT TRANSIT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT04VY.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONTAINER-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(12).
           05  CONT-PERIL-CODE            PIC X(4).
           05  CONT-STATUS-CODE           PIC X(3).
           05  CONT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONT-PRIORITY              PIC S9(9) COMP.
           05  CONT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONT-VESSEL-NAME           PIC X(40).
           05  CONT-UPDATED-TS            PIC X(26).
           05  CONT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONT-CURRENCY-CODE         PIC X(3).
           05  CONT-FILLER          PIC X(38).
