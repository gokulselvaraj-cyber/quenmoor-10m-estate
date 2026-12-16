      * ==================================================================
      * COPYBOOK : RETI01H8 - APAC INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI01H8.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(10).
           05  RETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETI-CURRENCY-CODE         PIC X(3).
           05  RETI-CARGO-CLASS           PIC X(4).
           05  RETI-VESSEL-NAME           PIC X(40).
           05  RETI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETI-PRIORITY              PIC S9(9) COMP.
           05  RETI-CREATED-TS            PIC X(26).
           05  RETI-PORT-OF-DISCHARGE     PIC X(5).
           05  RETI-QUANTITY              PIC S9(9) COMP.
           05  RETI-PORT-OF-LOADING       PIC X(5).
           05  RETI-FILLER          PIC X(36).
