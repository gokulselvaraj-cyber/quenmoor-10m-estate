      * ==================================================================
      * COPYBOOK : PERO07FJ - IBERIA1OFFSHORE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERO07FJ.
           05  PERO-REC-TYPE        PIC X(2).
           05  PERO-PERIL-NO              PIC X(12).
           05  PERO-OFFSHORE-REF          PIC X(12).
           05  PERO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERO-STATUS-CODE           PIC X(3).
           05  PERO-PORT-OF-DISCHARGE     PIC X(5).
           05  PERO-VOYAGE-REF            PIC X(16).
           05  PERO-PRIORITY              PIC S9(9) COMP.
           05  PERO-PORT-OF-LOADING       PIC X(5).
           05  PERO-FILLER          PIC X(23).
