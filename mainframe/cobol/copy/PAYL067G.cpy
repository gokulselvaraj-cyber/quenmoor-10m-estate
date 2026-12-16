      * ==================================================================
      * COPYBOOK : PAYL067G - AMER1LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL067G.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(10).
           05  PAYL-REMARKS               PIC X(120).
           05  PAYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYL-VESSEL-NAME           PIC X(40).
           05  PAYL-CREATED-TS            PIC X(26).
           05  PAYL-CREATED-BY            PIC X(12).
           05  PAYL-PORT-OF-LOADING       PIC X(5).
           05  PAYL-FILLER          PIC X(20).
