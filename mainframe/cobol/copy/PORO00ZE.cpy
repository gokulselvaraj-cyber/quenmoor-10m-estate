      * ==================================================================
      * COPYBOOK : PORO00ZE - EMEA OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO00ZE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(12).
           05  PORO-CANCELLED-FLAG        PIC X.
           05  PORO-CREATED-TS            PIC X(26).
           05  PORO-TREATY-REF            PIC X(12).
           05  PORO-VOYAGE-REF            PIC X(16).
           05  PORO-UPDATED-TS            PIC X(26).
           05  PORO-COUNTRY-CODE          PIC X(2).
           05  PORO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORO-FILLER          PIC X(18).
