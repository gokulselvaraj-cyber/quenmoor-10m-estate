      * ==================================================================
      * COPYBOOK : EXPB0019 - BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB0019.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(16).
           05  EXPB-REMARKS               PIC X(120).
           05  EXPB-CANCELLED-FLAG        PIC X.
           05  EXPB-SURVEYOR-REF          PIC X(12).
           05  EXPB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPB-CURRENCY-CODE         PIC X(3).
           05  EXPB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPB-PERIL-CODE            PIC X(4).
           05  EXPB-FILLER          PIC X(37).
