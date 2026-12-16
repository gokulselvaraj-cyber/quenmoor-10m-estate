      * ==================================================================
      * COPYBOOK : WARM02EB - NORDIC MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM02EB.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(16).
           05  WARM-PORT-OF-DISCHARGE     PIC X(5).
           05  WARM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARM-VOYAGE-REF            PIC X(16).
           05  WARM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARM-TREATY-REF            PIC X(12).
           05  WARM-FILLER          PIC X(27).
