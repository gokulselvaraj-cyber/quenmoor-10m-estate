      * ==================================================================
      * COPYBOOK : MANB06KZ - AMER1BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB06KZ.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(16).
           05  MANB-REMARKS               PIC X(120).
           05  MANB-PERIL-CODE            PIC X(4).
           05  MANB-CREATED-BY            PIC X(12).
           05  MANB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANB-STATUS-CODE           PIC X(3).
           05  MANB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANB-LINE-COUNT            PIC S9(9) COMP.
           05  MANB-FILLER          PIC X(27).
