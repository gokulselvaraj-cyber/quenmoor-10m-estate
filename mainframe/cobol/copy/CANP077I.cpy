      * ==================================================================
      * COPYBOOK : CANP077I - NORDIC1PROJECT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANP077I.
           05  CANP-REC-TYPE        PIC X(2).
           05  CANP-CANCELLATION-NO       PIC X(12).
           05  CANP-PROJECT-REF           PIC X(16).
           05  CANP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANP-LIEN-FLAG             PIC X.
           05  CANP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANP-EFFECTIVE-DATE        PIC 9(8).
           05  CANP-EFFECTIVE-DATE-R REDEFINES CANP-EFFECTIVE-DATE.
               10  CANP-YYYY  PIC 9(4).
               10  CANP-MM    PIC 99.
               10  CANP-DD    PIC 99.
           05  CANP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANP-TREATY-REF            PIC X(12).
           05  CANP-FILLER          PIC X(22).
