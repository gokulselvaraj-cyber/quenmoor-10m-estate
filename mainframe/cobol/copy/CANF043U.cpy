      * ==================================================================
      * COPYBOOK : CANF043U - BALTIC FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF043U.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(10).
           05  CANF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANF-CANCELLED-FLAG        PIC X.
           05  CANF-COUNTRY-CODE          PIC X(2).
           05  CANF-CARGO-CLASS           PIC X(4).
           05  CANF-VESSEL-NAME           PIC X(40).
           05  CANF-INSURED-NAME          PIC X(60).
           05  CANF-CREATED-TS            PIC X(26).
           05  CANF-QUANTITY              PIC S9(9) COMP.
           05  CANF-VOYAGE-REF            PIC X(16).
           05  CANF-BROKER-REF            PIC X(14).
           05  CANF-FILLER          PIC X(34).
