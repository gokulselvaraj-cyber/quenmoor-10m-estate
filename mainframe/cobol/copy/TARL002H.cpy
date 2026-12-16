      * ==================================================================
      * COPYBOOK : TARL002H - LIABILITY TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARL002H.
           05  TARL-REC-TYPE        PIC X(2).
           05  TARL-TARIFF-NO             PIC X(12).
           05  TARL-LIABILITY-REF         PIC X(12).
           05  TARL-LIEN-FLAG             PIC X.
           05  TARL-PORT-OF-DISCHARGE     PIC X(5).
           05  TARL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARL-BROKER-REF            PIC X(14).
           05  TARL-VESSEL-NAME           PIC X(40).
           05  TARL-CURRENCY-CODE         PIC X(3).
           05  TARL-UPDATED-TS            PIC X(26).
           05  TARL-PORT-OF-LOADING       PIC X(5).
           05  TARL-FILLER          PIC X(33).
