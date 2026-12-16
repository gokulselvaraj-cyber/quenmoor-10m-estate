      * ==================================================================
      * COPYBOOK : LINM02MU - NORDIC MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM02MU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(12).
           05  LINM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINM-CANCELLED-FLAG        PIC X.
           05  LINM-PORT-OF-LOADING       PIC X(5).
           05  LINM-SURVEYOR-REF          PIC X(12).
           05  LINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINM-PRIORITY              PIC S9(9) COMP.
           05  LINM-UPDATED-TS            PIC X(26).
           05  LINM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINM-VOYAGE-REF            PIC X(16).
           05  LINM-COUNTRY-CODE          PIC X(2).
           05  LINM-FILLER          PIC X(22).
