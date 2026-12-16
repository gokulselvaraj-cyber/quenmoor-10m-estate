      * ==================================================================
      * COPYBOOK : CURH04XF - LEVANT HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH04XF.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(12).
           05  CURH-CREATED-BY            PIC X(12).
           05  CURH-PORT-OF-DISCHARGE     PIC X(5).
           05  CURH-CANCELLED-FLAG        PIC X.
           05  CURH-BROKER-REF            PIC X(14).
           05  CURH-CURRENCY-CODE         PIC X(3).
           05  CURH-PERIL-CODE            PIC X(4).
           05  CURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURH-CARGO-CLASS           PIC X(4).
           05  CURH-FILLER          PIC X(19).
