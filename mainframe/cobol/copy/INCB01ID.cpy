      * ==================================================================
      * COPYBOOK : INCB01ID - APAC BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB01ID.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(12).
           05  INCB-PORT-OF-DISCHARGE     PIC X(5).
           05  INCB-UPDATED-TS            PIC X(26).
           05  INCB-PERIL-CODE            PIC X(4).
           05  INCB-VESSEL-NAME           PIC X(40).
           05  INCB-CARGO-CLASS           PIC X(4).
           05  INCB-SETTLEMENT-DATE       PIC 9(8).
           05  INCB-SETTLEMENT-DATE-R REDEFINES INCB-SETTLEMENT-DATE.
               10  INCB-YYYY  PIC 9(4).
               10  INCB-MM    PIC 99.
               10  INCB-DD    PIC 99.
           05  INCB-LIEN-FLAG             PIC X.
           05  INCB-FILLER          PIC X(29).
