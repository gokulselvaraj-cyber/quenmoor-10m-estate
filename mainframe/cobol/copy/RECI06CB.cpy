      * ==================================================================
      * COPYBOOK : RECI06CB - AMER1INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI06CB.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(16).
           05  RECI-LINE-COUNT            PIC S9(9) COMP.
           05  RECI-PERIL-CODE            PIC X(4).
           05  RECI-TREATY-REF            PIC X(12).
           05  RECI-UPDATED-TS            PIC X(26).
           05  RECI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECI-VOYAGE-REF            PIC X(16).
           05  RECI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECI-COUNTRY-CODE          PIC X(2).
           05  RECI-FILLER          PIC X(27).
