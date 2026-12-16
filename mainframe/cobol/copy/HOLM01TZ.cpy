      * ==================================================================
      * COPYBOOK : HOLM01TZ - AMER MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM01TZ.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(12).
           05  HOLM-REMARKS               PIC X(120).
           05  HOLM-PORT-OF-LOADING       PIC X(5).
           05  HOLM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLM-LINE-COUNT            PIC S9(9) COMP.
           05  HOLM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLM-QUANTITY              PIC S9(9) COMP.
           05  HOLM-CREATED-TS            PIC X(26).
           05  HOLM-TREATY-REF            PIC X(12).
           05  HOLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLM-FILLER          PIC X(39).
