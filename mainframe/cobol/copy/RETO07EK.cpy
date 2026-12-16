      * ==================================================================
      * COPYBOOK : RETO07EK - IBERIA1OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO07EK.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(10).
           05  RETO-PORT-OF-LOADING       PIC X(5).
           05  RETO-PORT-OF-DISCHARGE     PIC X(5).
           05  RETO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETO-INSURED-NAME          PIC X(60).
           05  RETO-CREATED-BY            PIC X(12).
           05  RETO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETO-QUANTITY              PIC S9(9) COMP.
           05  RETO-FILLER          PIC X(36).
