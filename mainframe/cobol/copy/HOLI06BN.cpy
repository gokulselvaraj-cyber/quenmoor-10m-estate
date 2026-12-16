      * ==================================================================
      * COPYBOOK : HOLI06BN - AMER1INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI06BN.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(12).
           05  HOLI-VESSEL-NAME           PIC X(40).
           05  HOLI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLI-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLI-PORT-OF-LOADING       PIC X(5).
           05  HOLI-VOYAGE-REF            PIC X(16).
           05  HOLI-UPDATED-TS            PIC X(26).
           05  HOLI-LINE-COUNT            PIC S9(9) COMP.
           05  HOLI-QUANTITY              PIC S9(9) COMP.
           05  HOLI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLI-FILLER          PIC X(27).
