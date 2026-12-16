      * ==================================================================
      * COPYBOOK : CANB02Y6 - IBERIA BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB02Y6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(16).
           05  CANB-VOYAGE-REF            PIC X(16).
           05  CANB-PERIL-CODE            PIC X(4).
           05  CANB-QUANTITY              PIC S9(9) COMP.
           05  CANB-CREATED-TS            PIC X(26).
           05  CANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANB-COUNTRY-CODE          PIC X(2).
           05  CANB-LIEN-FLAG             PIC X.
           05  CANB-TREATY-REF            PIC X(12).
           05  CANB-REMARKS               PIC X(120).
           05  CANB-FILLER          PIC X(22).
