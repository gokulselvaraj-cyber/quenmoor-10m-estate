      * ==================================================================
      * COPYBOOK : LIMH03BQ - IBERIA HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH03BQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(16).
           05  LIMH-UPDATED-TS            PIC X(26).
           05  LIMH-TREATY-REF            PIC X(12).
           05  LIMH-PORT-OF-LOADING       PIC X(5).
           05  LIMH-PRIORITY              PIC S9(9) COMP.
           05  LIMH-QUANTITY              PIC S9(9) COMP.
           05  LIMH-VOYAGE-REF            PIC X(16).
           05  LIMH-STATUS-CODE           PIC X(3).
           05  LIMH-FILLER          PIC X(30).
