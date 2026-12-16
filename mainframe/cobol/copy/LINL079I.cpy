      * ==================================================================
      * COPYBOOK : LINL079I - IBERIA1LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL079I.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(12).
           05  LINL-BROKER-REF            PIC X(14).
           05  LINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINL-PERIL-CODE            PIC X(4).
           05  LINL-TREATY-REF            PIC X(12).
           05  LINL-QUANTITY              PIC S9(9) COMP.
           05  LINL-UPDATED-TS            PIC X(26).
           05  LINL-VOYAGE-REF            PIC X(16).
           05  LINL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINL-FILLER          PIC X(22).
