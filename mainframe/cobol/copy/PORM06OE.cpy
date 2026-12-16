      * ==================================================================
      * COPYBOOK : PORM06OE - NORDIC1MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM06OE.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(10).
           05  PORM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORM-LINE-COUNT            PIC S9(9) COMP.
           05  PORM-PORT-OF-DISCHARGE     PIC X(5).
           05  PORM-SURVEYOR-REF          PIC X(12).
           05  PORM-UPDATED-TS            PIC X(26).
           05  PORM-TREATY-REF            PIC X(12).
           05  PORM-STATUS-CODE           PIC X(3).
           05  PORM-PORT-OF-LOADING       PIC X(5).
           05  PORM-FILLER          PIC X(30).
