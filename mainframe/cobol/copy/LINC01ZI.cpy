      * ==================================================================
      * COPYBOOK : LINC01ZI - AMER CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC01ZI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(12).
           05  LINC-VOYAGE-REF            PIC X(16).
           05  LINC-LINE-COUNT            PIC S9(9) COMP.
           05  LINC-PORT-OF-DISCHARGE     PIC X(5).
           05  LINC-TREATY-REF            PIC X(12).
           05  LINC-PRIORITY              PIC S9(9) COMP.
           05  LINC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINC-CURRENCY-CODE         PIC X(3).
           05  LINC-FILLER          PIC X(22).
