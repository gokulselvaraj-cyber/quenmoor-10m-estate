      * ==================================================================
      * COPYBOOK : SLIR02YH - IBERIA REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR02YH.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(12).
           05  SLIR-PORT-OF-LOADING       PIC X(5).
           05  SLIR-BROKER-REF            PIC X(14).
           05  SLIR-SURVEYOR-REF          PIC X(12).
           05  SLIR-REMARKS               PIC X(120).
           05  SLIR-CURRENCY-CODE         PIC X(3).
           05  SLIR-COUNTRY-CODE          PIC X(2).
           05  SLIR-UPDATED-TS            PIC X(26).
           05  SLIR-CANCELLED-FLAG        PIC X.
           05  SLIR-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIR-VESSEL-NAME           PIC X(40).
           05  SLIR-FILLER          PIC X(33).
