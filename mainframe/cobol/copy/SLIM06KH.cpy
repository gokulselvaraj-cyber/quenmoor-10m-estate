      * ==================================================================
      * COPYBOOK : SLIM06KH - AMER1MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM06KH.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(16).
           05  SLIM-APPROVED-FLAG         PIC X.
           05  SLIM-CURRENCY-CODE         PIC X(3).
           05  SLIM-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIM-VOYAGE-REF            PIC X(16).
           05  SLIM-COUNTRY-CODE          PIC X(2).
           05  SLIM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIM-FILLER          PIC X(33).
