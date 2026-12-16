      * ==================================================================
      * COPYBOOK : RENM02O5 - NORDIC MARINE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENM02O5.
           05  RENM-REC-TYPE        PIC X(2).
           05  RENM-RENEWAL-NO            PIC X(12).
           05  RENM-MARINE-REF            PIC X(12).
           05  RENM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENM-CANCELLED-FLAG        PIC X.
           05  RENM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENM-PRIORITY              PIC S9(9) COMP.
           05  RENM-COUNTRY-CODE          PIC X(2).
           05  RENM-SURVEYOR-REF          PIC X(12).
           05  RENM-FILLER          PIC X(21).
