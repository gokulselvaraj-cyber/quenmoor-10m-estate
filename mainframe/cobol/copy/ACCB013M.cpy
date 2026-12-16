      * ==================================================================
      * COPYBOOK : ACCB013M - EMEA BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB013M.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(12).
           05  ACCB-QUANTITY              PIC S9(9) COMP.
           05  ACCB-VOYAGE-REF            PIC X(16).
           05  ACCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCB-CREATED-TS            PIC X(26).
           05  ACCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCB-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCB-COUNTRY-CODE          PIC X(2).
           05  ACCB-PORT-OF-LOADING       PIC X(5).
           05  ACCB-CREATED-BY            PIC X(12).
           05  ACCB-FILLER          PIC X(26).
