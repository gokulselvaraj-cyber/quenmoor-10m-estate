      * ==================================================================
      * COPYBOOK : PAYL03ZG - BALTIC LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL03ZG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(10).
           05  PAYL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYL-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-TREATY-REF            PIC X(12).
           05  PAYL-UPDATED-TS            PIC X(26).
           05  PAYL-VOYAGE-REF            PIC X(16).
           05  PAYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYL-PORT-OF-LOADING       PIC X(5).
           05  PAYL-COUNTRY-CODE          PIC X(2).
           05  PAYL-LINE-COUNT            PIC S9(9) COMP.
           05  PAYL-FILLER          PIC X(20).
