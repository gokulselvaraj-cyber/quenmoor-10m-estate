      * ==================================================================
      * COPYBOOK : VESB00XP - EMEA BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB00XP.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(12).
           05  VESB-CREATED-TS            PIC X(26).
           05  VESB-INSURED-NAME          PIC X(60).
           05  VESB-PORT-OF-DISCHARGE     PIC X(5).
           05  VESB-TREATY-REF            PIC X(12).
           05  VESB-CANCELLED-FLAG        PIC X.
           05  VESB-CURRENCY-CODE         PIC X(3).
           05  VESB-PERIL-CODE            PIC X(4).
           05  VESB-FILLER          PIC X(29).
