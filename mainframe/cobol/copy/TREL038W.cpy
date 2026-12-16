      * ==================================================================
      * COPYBOOK : TREL038W - IBERIA LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL038W.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(10).
           05  TREL-SETTLEMENT-DATE       PIC 9(8).
           05  TREL-SETTLEMENT-DATE-R REDEFINES TREL-SETTLEMENT-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREL-TREATY-REF            PIC X(12).
           05  TREL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREL-PRIORITY              PIC S9(9) COMP.
           05  TREL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREL-VESSEL-NAME           PIC X(40).
           05  TREL-PORT-OF-DISCHARGE     PIC X(5).
           05  TREL-BROKER-REF            PIC X(14).
           05  TREL-FILLER          PIC X(24).
