      * ==================================================================
      * COPYBOOK : ACCB04FM - BALTIC BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB04FM.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(16).
           05  ACCB-PRIORITY              PIC S9(9) COMP.
           05  ACCB-VOYAGE-REF            PIC X(16).
           05  ACCB-COUNTRY-CODE          PIC X(2).
           05  ACCB-REMARKS               PIC X(120).
           05  ACCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCB-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCB-SURVEYOR-REF          PIC X(12).
           05  ACCB-CREATED-TS            PIC X(26).
           05  ACCB-FILLER          PIC X(26).
