      * ==================================================================
      * COPYBOOK : CANL06P6 - NORDIC1LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL06P6.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(10).
           05  CANL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANL-COUNTRY-CODE          PIC X(2).
           05  CANL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANL-APPROVED-FLAG         PIC X.
           05  CANL-BROKER-REF            PIC X(14).
           05  CANL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANL-REMARKS               PIC X(120).
           05  CANL-LIEN-FLAG             PIC X.
           05  CANL-CREATED-TS            PIC X(26).
           05  CANL-PORT-OF-LOADING       PIC X(5).
           05  CANL-CANCELLED-FLAG        PIC X.
           05  CANL-FILLER          PIC X(34).
