      * ==================================================================
      * COPYBOOK : CANP027I - AMER PROJECT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANP027I.
           05  CANP-REC-TYPE        PIC X(2).
           05  CANP-CANCELLATION-NO       PIC X(12).
           05  CANP-PROJECT-REF           PIC X(10).
           05  CANP-VESSEL-NAME           PIC X(40).
           05  CANP-VOYAGE-REF            PIC X(16).
           05  CANP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANP-REMARKS               PIC X(120).
           05  CANP-QUANTITY              PIC S9(9) COMP.
           05  CANP-CANCELLED-FLAG        PIC X.
           05  CANP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANP-EFFECTIVE-DATE        PIC 9(8).
           05  CANP-EFFECTIVE-DATE-R REDEFINES CANP-EFFECTIVE-DATE.
               10  CANP-YYYY  PIC 9(4).
               10  CANP-MM    PIC 99.
               10  CANP-DD    PIC 99.
           05  CANP-PORT-OF-LOADING       PIC X(5).
           05  CANP-SETTLEMENT-DATE       PIC 9(8).
           05  CANP-SETTLEMENT-DATE-R REDEFINES CANP-SETTLEMENT-DATE.
               10  CANP-YYYY  PIC 9(4).
               10  CANP-MM    PIC 99.
               10  CANP-DD    PIC 99.
           05  CANP-FILLER          PIC X(22).
