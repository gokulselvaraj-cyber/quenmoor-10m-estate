      * ==================================================================
      * COPYBOOK : PREB03J5 - GULF BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB03J5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(12).
           05  PREB-PERIL-CODE            PIC X(4).
           05  PREB-CANCELLED-FLAG        PIC X.
           05  PREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREB-VOYAGE-REF            PIC X(16).
           05  PREB-APPROVED-FLAG         PIC X.
           05  PREB-CREATED-TS            PIC X(26).
           05  PREB-CONTACT-EMAIL         PIC X(80).
           05  PREB-INSURED-NAME          PIC X(60).
           05  PREB-FILLER          PIC X(33).
