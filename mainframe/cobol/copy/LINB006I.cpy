      * ==================================================================
      * COPYBOOK : LINB006I - BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB006I.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(12).
           05  LINB-VOYAGE-REF            PIC X(16).
           05  LINB-UPDATED-TS            PIC X(26).
           05  LINB-COUNTRY-CODE          PIC X(2).
           05  LINB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINB-QUANTITY              PIC S9(9) COMP.
           05  LINB-CURRENCY-CODE         PIC X(3).
           05  LINB-CREATED-BY            PIC X(12).
           05  LINB-CANCELLED-FLAG        PIC X.
           05  LINB-INSURED-NAME          PIC X(60).
           05  LINB-PORT-OF-DISCHARGE     PIC X(5).
           05  LINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINB-FILLER          PIC X(34).
