      * ==================================================================
      * COPYBOOK : WARM06AB - AMER1MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM06AB.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(12).
           05  WARM-BROKER-REF            PIC X(14).
           05  WARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARM-PRIORITY              PIC S9(9) COMP.
           05  WARM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARM-LIEN-FLAG             PIC X.
           05  WARM-UPDATED-TS            PIC X(26).
           05  WARM-FILLER          PIC X(27).
