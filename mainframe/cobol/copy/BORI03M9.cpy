      * ==================================================================
      * COPYBOOK : BORI03M9 - GULF INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI03M9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(16).
           05  BORI-VESSEL-NAME           PIC X(40).
           05  BORI-TREATY-REF            PIC X(12).
           05  BORI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORI-VOYAGE-REF            PIC X(16).
           05  BORI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORI-CURRENCY-CODE         PIC X(3).
           05  BORI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORI-CREATED-TS            PIC X(26).
           05  BORI-LINE-COUNT            PIC S9(9) COMP.
           05  BORI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORI-FILLER          PIC X(25).
