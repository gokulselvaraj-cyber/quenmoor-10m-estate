      * ==================================================================
      * COPYBOOK : CESB068V - AMER1BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB068V.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(10).
           05  CESB-CURRENCY-CODE         PIC X(3).
           05  CESB-APPROVED-FLAG         PIC X.
           05  CESB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESB-STATUS-CODE           PIC X(3).
           05  CESB-PORT-OF-DISCHARGE     PIC X(5).
           05  CESB-UPDATED-TS            PIC X(26).
           05  CESB-VOYAGE-REF            PIC X(16).
           05  CESB-CARGO-CLASS           PIC X(4).
           05  CESB-FILLER          PIC X(23).
