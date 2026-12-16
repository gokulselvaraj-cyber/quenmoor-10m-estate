      * ==================================================================
      * COPYBOOK : RATO03OG - GULF OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO03OG.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(12).
           05  RATO-CURRENCY-CODE         PIC X(3).
           05  RATO-TREATY-REF            PIC X(12).
           05  RATO-COUNTRY-CODE          PIC X(2).
           05  RATO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATO-VOYAGE-REF            PIC X(16).
           05  RATO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATO-CREATED-TS            PIC X(26).
           05  RATO-VESSEL-NAME           PIC X(40).
           05  RATO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATO-FILLER          PIC X(32).
