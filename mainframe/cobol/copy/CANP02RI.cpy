      * ==================================================================
      * COPYBOOK : CANP02RI - NORDIC PROJECT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANP02RI.
           05  CANP-REC-TYPE        PIC X(2).
           05  CANP-CANCELLATION-NO       PIC X(12).
           05  CANP-PROJECT-REF           PIC X(12).
           05  CANP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANP-SETTLEMENT-DATE       PIC 9(8).
           05  CANP-SETTLEMENT-DATE-R REDEFINES CANP-SETTLEMENT-DATE.
               10  CANP-YYYY  PIC 9(4).
               10  CANP-MM    PIC 99.
               10  CANP-DD    PIC 99.
           05  CANP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANP-COUNTRY-CODE          PIC X(2).
           05  CANP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANP-LIEN-FLAG             PIC X.
           05  CANP-QUANTITY              PIC S9(9) COMP.
           05  CANP-CARGO-CLASS           PIC X(4).
           05  CANP-FILLER          PIC X(22).
