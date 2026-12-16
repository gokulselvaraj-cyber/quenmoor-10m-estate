      * ==================================================================
      * COPYBOOK : RECP06FN - AMER1PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP06FN.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-SURVEYOR-REF          PIC X(12).
           05  RECP-PERIL-CODE            PIC X(4).
           05  RECP-LINE-COUNT            PIC S9(9) COMP.
           05  RECP-CREATED-TS            PIC X(26).
           05  RECP-QUANTITY              PIC S9(9) COMP.
           05  RECP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECP-UPDATED-TS            PIC X(26).
           05  RECP-VESSEL-NAME           PIC X(40).
           05  RECP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECP-FILLER          PIC X(27).
