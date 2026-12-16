      * ==================================================================
      * COPYBOOK : DEDI021J - AMER INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI021J.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(10).
           05  DEDI-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDI-VESSEL-NAME           PIC X(40).
           05  DEDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDI-QUANTITY              PIC S9(9) COMP.
           05  DEDI-TREATY-REF            PIC X(12).
           05  DEDI-BROKER-REF            PIC X(14).
           05  DEDI-FILLER          PIC X(23).
