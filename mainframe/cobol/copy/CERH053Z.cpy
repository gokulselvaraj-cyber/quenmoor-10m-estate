      * ==================================================================
      * COPYBOOK : CERH053Z - EMEA1HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH053Z.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(16).
           05  CERH-VOYAGE-REF            PIC X(16).
           05  CERH-PORT-OF-DISCHARGE     PIC X(5).
           05  CERH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERH-CREATED-BY            PIC X(12).
           05  CERH-QUANTITY              PIC S9(9) COMP.
           05  CERH-CANCELLED-FLAG        PIC X.
           05  CERH-SURVEYOR-REF          PIC X(12).
           05  CERH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERH-UPDATED-TS            PIC X(26).
           05  CERH-INSURED-NAME          PIC X(60).
           05  CERH-TREATY-REF            PIC X(12).
           05  CERH-FILLER          PIC X(39).
