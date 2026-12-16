      * ==================================================================
      * COPYBOOK : MANB010Z - EMEA BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB010Z.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(10).
           05  MANB-LINE-COUNT            PIC S9(9) COMP.
           05  MANB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANB-VESSEL-NAME           PIC X(40).
           05  MANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANB-PERIL-CODE            PIC X(4).
           05  MANB-PORT-OF-DISCHARGE     PIC X(5).
           05  MANB-FILLER          PIC X(27).
