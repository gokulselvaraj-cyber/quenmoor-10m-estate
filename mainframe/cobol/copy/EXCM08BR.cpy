      * ==================================================================
      * COPYBOOK : EXCM08BR - GULF1MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM08BR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-SETTLEMENT-DATE       PIC 9(8).
           05  EXCM-SETTLEMENT-DATE-R REDEFINES EXCM-SETTLEMENT-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-VESSEL-NAME           PIC X(40).
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-UPDATED-TS            PIC X(26).
           05  EXCM-REMARKS               PIC X(120).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-FILLER          PIC X(31).
