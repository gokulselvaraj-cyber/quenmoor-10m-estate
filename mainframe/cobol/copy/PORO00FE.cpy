      * ==================================================================
      * COPYBOOK : PORO00FE - OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO00FE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(12).
           05  PORO-BROKER-REF            PIC X(14).
           05  PORO-SURVEYOR-REF          PIC X(12).
           05  PORO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORO-CREATED-TS            PIC X(26).
           05  PORO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORO-PORT-OF-DISCHARGE     PIC X(5).
           05  PORO-FILLER          PIC X(18).
