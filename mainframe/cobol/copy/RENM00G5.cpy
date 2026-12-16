      * ==================================================================
      * COPYBOOK : RENM00G5 - MARINE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENM00G5.
           05  RENM-REC-TYPE        PIC X(2).
           05  RENM-RENEWAL-NO            PIC X(12).
           05  RENM-MARINE-REF            PIC X(16).
           05  RENM-CREATED-TS            PIC X(26).
           05  RENM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENM-BROKER-REF            PIC X(14).
           05  RENM-LIEN-FLAG             PIC X.
           05  RENM-CONTACT-EMAIL         PIC X(80).
           05  RENM-INSURED-NAME          PIC X(60).
           05  RENM-PORT-OF-DISCHARGE     PIC X(5).
           05  RENM-VOYAGE-REF            PIC X(16).
           05  RENM-CANCELLED-FLAG        PIC X.
           05  RENM-FILLER          PIC X(21).
