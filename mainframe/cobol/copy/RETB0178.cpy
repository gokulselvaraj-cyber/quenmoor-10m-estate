      * ==================================================================
      * COPYBOOK : RETB0178 - APAC BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB0178.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(10).
           05  RETB-PORT-OF-LOADING       PIC X(5).
           05  RETB-CANCELLED-FLAG        PIC X.
           05  RETB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETB-INSURED-NAME          PIC X(60).
           05  RETB-UPDATED-TS            PIC X(26).
           05  RETB-PERIL-CODE            PIC X(4).
           05  RETB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETB-PORT-OF-DISCHARGE     PIC X(5).
           05  RETB-VESSEL-NAME           PIC X(40).
           05  RETB-LINE-COUNT            PIC S9(9) COMP.
           05  RETB-FILLER          PIC X(36).
