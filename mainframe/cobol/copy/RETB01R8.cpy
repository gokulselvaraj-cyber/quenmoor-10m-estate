      * ==================================================================
      * COPYBOOK : RETB01R8 - AMER BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB01R8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(16).
           05  RETB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETB-UPDATED-TS            PIC X(26).
           05  RETB-APPROVED-FLAG         PIC X.
           05  RETB-COUNTRY-CODE          PIC X(2).
           05  RETB-CREATED-BY            PIC X(12).
           05  RETB-CREATED-TS            PIC X(26).
           05  RETB-CONTACT-EMAIL         PIC X(80).
           05  RETB-PORT-OF-DISCHARGE     PIC X(5).
           05  RETB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETB-FILLER          PIC X(36).
