      * ==================================================================
      * COPYBOOK : RECH02WZ - IBERIA HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH02WZ.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(12).
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-PORT-OF-DISCHARGE     PIC X(5).
           05  RECH-CURRENCY-CODE         PIC X(3).
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECH-UPDATED-TS            PIC X(26).
           05  RECH-COUNTRY-CODE          PIC X(2).
           05  RECH-SURVEYOR-REF          PIC X(12).
           05  RECH-APPROVED-FLAG         PIC X.
           05  RECH-FILLER          PIC X(27).
