      * ==================================================================
      * COPYBOOK : PORO01JE - APAC OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO01JE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(10).
           05  PORO-TREATY-REF            PIC X(12).
           05  PORO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORO-PERIL-CODE            PIC X(4).
           05  PORO-CANCELLED-FLAG        PIC X.
           05  PORO-PRIORITY              PIC S9(9) COMP.
           05  PORO-COUNTRY-CODE          PIC X(2).
           05  PORO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORO-FILLER          PIC X(18).
