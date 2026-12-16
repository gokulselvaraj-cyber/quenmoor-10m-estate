      * ==================================================================
      * COPYBOOK : CANF04NU - LEVANT FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF04NU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(10).
           05  CANF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANF-VOYAGE-REF            PIC X(16).
           05  CANF-CURRENCY-CODE         PIC X(3).
           05  CANF-VESSEL-NAME           PIC X(40).
           05  CANF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANF-REMARKS               PIC X(120).
           05  CANF-LINE-COUNT            PIC S9(9) COMP.
           05  CANF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANF-FILLER          PIC X(34).
