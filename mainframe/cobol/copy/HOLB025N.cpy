      * ==================================================================
      * COPYBOOK : HOLB025N - AMER BROKER HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLB025N.
           05  HOLB-REC-TYPE        PIC X(2).
           05  HOLB-HOLD-NO               PIC X(12).
           05  HOLB-BROKER-REF            PIC X(10).
           05  HOLB-CURRENCY-CODE         PIC X(3).
           05  HOLB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLB-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLB-STATUS-CODE           PIC X(3).
           05  HOLB-FILLER          PIC X(27).
