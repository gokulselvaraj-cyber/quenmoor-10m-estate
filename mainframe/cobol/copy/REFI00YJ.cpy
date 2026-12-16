      * ==================================================================
      * COPYBOOK : REFI00YJ - EMEA INLAND REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFI00YJ.
           05  REFI-REC-TYPE        PIC X(2).
           05  REFI-REFERRAL-NO           PIC X(12).
           05  REFI-INLAND-REF            PIC X(16).
           05  REFI-CANCELLED-FLAG        PIC X.
           05  REFI-CREATED-BY            PIC X(12).
           05  REFI-CARGO-CLASS           PIC X(4).
           05  REFI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFI-CREATED-TS            PIC X(26).
           05  REFI-EXPIRY-DATE           PIC 9(8).
           05  REFI-EXPIRY-DATE-R REDEFINES REFI-EXPIRY-DATE.
               10  REFI-YYYY  PIC 9(4).
               10  REFI-MM    PIC 99.
               10  REFI-DD    PIC 99.
           05  REFI-VOYAGE-REF            PIC X(16).
           05  REFI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFI-SETTLEMENT-DATE       PIC 9(8).
           05  REFI-SETTLEMENT-DATE-R REDEFINES REFI-SETTLEMENT-DATE.
               10  REFI-YYYY  PIC 9(4).
               10  REFI-MM    PIC 99.
               10  REFI-DD    PIC 99.
           05  REFI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFI-PORT-OF-DISCHARGE     PIC X(5).
           05  REFI-FILLER          PIC X(35).
