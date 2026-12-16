      * ==================================================================
      * COPYBOOK : CANF07ZU - GULF1FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF07ZU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(16).
           05  CANF-CREATED-TS            PIC X(26).
           05  CANF-CANCELLED-FLAG        PIC X.
           05  CANF-QUANTITY              PIC S9(9) COMP.
           05  CANF-PORT-OF-LOADING       PIC X(5).
           05  CANF-COUNTRY-CODE          PIC X(2).
           05  CANF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANF-PERIL-CODE            PIC X(4).
           05  CANF-CONTACT-EMAIL         PIC X(80).
           05  CANF-FILLER          PIC X(34).
