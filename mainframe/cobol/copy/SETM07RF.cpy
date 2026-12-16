      * ==================================================================
      * COPYBOOK : SETM07RF - IBERIA1MARINE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETM07RF.
           05  SETM-REC-TYPE        PIC X(2).
           05  SETM-SETTLEMENT-NO         PIC X(12).
           05  SETM-MARINE-REF            PIC X(16).
           05  SETM-PRIORITY              PIC S9(9) COMP.
           05  SETM-EXPIRY-DATE           PIC 9(8).
           05  SETM-EXPIRY-DATE-R REDEFINES SETM-EXPIRY-DATE.
               10  SETM-YYYY  PIC 9(4).
               10  SETM-MM    PIC 99.
               10  SETM-DD    PIC 99.
           05  SETM-CARGO-CLASS           PIC X(4).
           05  SETM-CANCELLED-FLAG        PIC X.
           05  SETM-SURVEYOR-REF          PIC X(12).
           05  SETM-VOYAGE-REF            PIC X(16).
           05  SETM-VESSEL-NAME           PIC X(40).
           05  SETM-SETTLEMENT-DATE       PIC 9(8).
           05  SETM-SETTLEMENT-DATE-R REDEFINES SETM-SETTLEMENT-DATE.
               10  SETM-YYYY  PIC 9(4).
               10  SETM-MM    PIC 99.
               10  SETM-DD    PIC 99.
           05  SETM-PORT-OF-DISCHARGE     PIC X(5).
           05  SETM-BROKER-REF            PIC X(14).
           05  SETM-CREATED-TS            PIC X(26).
           05  SETM-FILLER          PIC X(19).
