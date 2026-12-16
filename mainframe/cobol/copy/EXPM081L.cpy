      * ==================================================================
      * COPYBOOK : EXPM081L - GULF1MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM081L.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(12).
           05  EXPM-PORT-OF-LOADING       PIC X(5).
           05  EXPM-UPDATED-TS            PIC X(26).
           05  EXPM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPM-PRIORITY              PIC S9(9) COMP.
           05  EXPM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPM-CREATED-BY            PIC X(12).
           05  EXPM-CONTACT-EMAIL         PIC X(80).
           05  EXPM-BROKER-REF            PIC X(14).
           05  EXPM-FILLER          PIC X(25).
