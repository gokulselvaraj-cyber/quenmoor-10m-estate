      * ==================================================================
      * COPYBOOK : WARI01BZ - APAC INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI01BZ.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(10).
           05  WARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARI-VOYAGE-REF            PIC X(16).
           05  WARI-BROKER-REF            PIC X(14).
           05  WARI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARI-COUNTRY-CODE          PIC X(2).
           05  WARI-CANCELLED-FLAG        PIC X.
           05  WARI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARI-PORT-OF-DISCHARGE     PIC X(5).
           05  WARI-CREATED-TS            PIC X(26).
           05  WARI-FILLER          PIC X(39).
