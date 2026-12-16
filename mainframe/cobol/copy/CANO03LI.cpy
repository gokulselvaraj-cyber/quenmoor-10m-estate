      * ==================================================================
      * COPYBOOK : CANO03LI - GULF OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO03LI.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(16).
           05  CANO-INSURED-NAME          PIC X(60).
           05  CANO-SURVEYOR-REF          PIC X(12).
           05  CANO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANO-PORT-OF-LOADING       PIC X(5).
           05  CANO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANO-CURRENCY-CODE         PIC X(3).
           05  CANO-FILLER          PIC X(22).
