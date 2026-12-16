      * ==================================================================
      * COPYBOOK : RECM00AK - MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM00AK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(12).
           05  RECM-REMARKS               PIC X(120).
           05  RECM-BROKER-REF            PIC X(14).
           05  RECM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-CURRENCY-CODE         PIC X(3).
           05  RECM-CREATED-BY            PIC X(12).
           05  RECM-VOYAGE-REF            PIC X(16).
           05  RECM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECM-EFFECTIVE-DATE        PIC 9(8).
           05  RECM-EFFECTIVE-DATE-R REDEFINES RECM-EFFECTIVE-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-PORT-OF-LOADING       PIC X(5).
           05  RECM-UPDATED-TS            PIC X(26).
           05  RECM-SETTLEMENT-DATE       PIC 9(8).
           05  RECM-SETTLEMENT-DATE-R REDEFINES RECM-SETTLEMENT-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-FILLER          PIC X(36).
