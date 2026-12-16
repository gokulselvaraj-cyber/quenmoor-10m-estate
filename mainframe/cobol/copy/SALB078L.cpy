      * ==================================================================
      * COPYBOOK : SALB078L - IBERIA1BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB078L.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(12).
           05  SALB-PORT-OF-DISCHARGE     PIC X(5).
           05  SALB-CREATED-TS            PIC X(26).
           05  SALB-LINE-COUNT            PIC S9(9) COMP.
           05  SALB-CANCELLED-FLAG        PIC X.
           05  SALB-CARGO-CLASS           PIC X(4).
           05  SALB-SETTLEMENT-DATE       PIC 9(8).
           05  SALB-SETTLEMENT-DATE-R REDEFINES SALB-SETTLEMENT-DATE.
               10  SALB-YYYY  PIC 9(4).
               10  SALB-MM    PIC 99.
               10  SALB-DD    PIC 99.
           05  SALB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALB-SURVEYOR-REF          PIC X(12).
           05  SALB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALB-VESSEL-NAME           PIC X(40).
           05  SALB-QUANTITY              PIC S9(9) COMP.
           05  SALB-FILLER          PIC X(37).
