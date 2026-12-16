      * ==================================================================
      * COPYBOOK : CANP08BI - GULF1PROJECT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANP08BI.
           05  CANP-REC-TYPE        PIC X(2).
           05  CANP-CANCELLATION-NO       PIC X(12).
           05  CANP-PROJECT-REF           PIC X(16).
           05  CANP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANP-COUNTRY-CODE          PIC X(2).
           05  CANP-VESSEL-NAME           PIC X(40).
           05  CANP-BROKER-REF            PIC X(14).
           05  CANP-TREATY-REF            PIC X(12).
           05  CANP-REMARKS               PIC X(120).
           05  CANP-PORT-OF-DISCHARGE     PIC X(5).
           05  CANP-EXPIRY-DATE           PIC 9(8).
           05  CANP-EXPIRY-DATE-R REDEFINES CANP-EXPIRY-DATE.
               10  CANP-YYYY  PIC 9(4).
               10  CANP-MM    PIC 99.
               10  CANP-DD    PIC 99.
           05  CANP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANP-FILLER          PIC X(22).
