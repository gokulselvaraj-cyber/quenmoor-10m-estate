      * ==================================================================
      * COPYBOOK : MANH07VN - GULF1HULL MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANH07VN.
           05  MANH-REC-TYPE        PIC X(2).
           05  MANH-MANIFEST-NO           PIC X(12).
           05  MANH-HULL-REF              PIC X(16).
           05  MANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANH-PRIORITY              PIC S9(9) COMP.
           05  MANH-BROKER-REF            PIC X(14).
           05  MANH-TREATY-REF            PIC X(12).
           05  MANH-CREATED-BY            PIC X(12).
           05  MANH-FILLER          PIC X(27).
