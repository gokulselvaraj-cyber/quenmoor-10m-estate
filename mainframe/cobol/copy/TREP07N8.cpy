      * ==================================================================
      * COPYBOOK : TREP07N8 - IBERIA1PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP07N8.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(12).
           05  TREP-VESSEL-NAME           PIC X(40).
           05  TREP-SURVEYOR-REF          PIC X(12).
           05  TREP-INSURED-NAME          PIC X(60).
           05  TREP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREP-PORT-OF-DISCHARGE     PIC X(5).
           05  TREP-CURRENCY-CODE         PIC X(3).
           05  TREP-LINE-COUNT            PIC S9(9) COMP.
           05  TREP-VOYAGE-REF            PIC X(16).
           05  TREP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREP-FILLER          PIC X(36).
