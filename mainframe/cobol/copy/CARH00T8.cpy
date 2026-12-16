      * ==================================================================
      * COPYBOOK : CARH00T8 - EMEA HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH00T8.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(12).
           05  CARH-CONTACT-EMAIL         PIC X(80).
           05  CARH-STATUS-CODE           PIC X(3).
           05  CARH-CANCELLED-FLAG        PIC X.
           05  CARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARH-UPDATED-TS            PIC X(26).
           05  CARH-REMARKS               PIC X(120).
           05  CARH-CREATED-BY            PIC X(12).
           05  CARH-PORT-OF-DISCHARGE     PIC X(5).
           05  CARH-VOYAGE-REF            PIC X(16).
           05  CARH-FILLER          PIC X(36).
