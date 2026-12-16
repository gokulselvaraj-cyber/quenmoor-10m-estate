      * ==================================================================
      * COPYBOOK : LINF0306 - IBERIA FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF0306.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(10).
           05  LINF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINF-TREATY-REF            PIC X(12).
           05  LINF-PORT-OF-LOADING       PIC X(5).
           05  LINF-REMARKS               PIC X(120).
           05  LINF-PORT-OF-DISCHARGE     PIC X(5).
           05  LINF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINF-BROKER-REF            PIC X(14).
           05  LINF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINF-SETTLEMENT-DATE       PIC 9(8).
           05  LINF-SETTLEMENT-DATE-R REDEFINES LINF-SETTLEMENT-DATE.
               10  LINF-YYYY  PIC 9(4).
               10  LINF-MM    PIC 99.
               10  LINF-DD    PIC 99.
           05  LINF-INSURED-NAME          PIC X(60).
           05  LINF-FILLER          PIC X(22).
