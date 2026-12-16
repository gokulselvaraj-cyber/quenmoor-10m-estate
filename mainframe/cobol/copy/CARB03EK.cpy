      * ==================================================================
      * COPYBOOK : CARB03EK - GULF BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB03EK.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(12).
           05  CARB-SURVEYOR-REF          PIC X(12).
           05  CARB-INSURED-NAME          PIC X(60).
           05  CARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARB-PORT-OF-DISCHARGE     PIC X(5).
           05  CARB-LIEN-FLAG             PIC X.
           05  CARB-CONTACT-EMAIL         PIC X(80).
           05  CARB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARB-REMARKS               PIC X(120).
           05  CARB-FILLER          PIC X(36).
