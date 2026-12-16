      * ==================================================================
      * COPYBOOK : RETO06AK - AMER1OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO06AK.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(10).
           05  RETO-LINE-COUNT            PIC S9(9) COMP.
           05  RETO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETO-COUNTRY-CODE          PIC X(2).
           05  RETO-UPDATED-TS            PIC X(26).
           05  RETO-APPROVED-FLAG         PIC X.
           05  RETO-FILLER          PIC X(36).
