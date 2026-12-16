      * ==================================================================
      * COPYBOOK : RESP0257 - AMER PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP0257.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(12).
           05  RESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESP-CREATED-TS            PIC X(26).
           05  RESP-BROKER-REF            PIC X(14).
           05  RESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESP-UPDATED-TS            PIC X(26).
           05  RESP-REMARKS               PIC X(120).
           05  RESP-PORT-OF-DISCHARGE     PIC X(5).
           05  RESP-FILLER          PIC X(35).
