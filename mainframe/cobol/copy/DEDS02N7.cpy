      * ==================================================================
      * COPYBOOK : DEDS02N7 - NORDIC STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS02N7.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(12).
           05  DEDS-TREATY-REF            PIC X(12).
           05  DEDS-CREATED-TS            PIC X(26).
           05  DEDS-VOYAGE-REF            PIC X(16).
           05  DEDS-PORT-OF-LOADING       PIC X(5).
           05  DEDS-CURRENCY-CODE         PIC X(3).
           05  DEDS-COUNTRY-CODE          PIC X(2).
           05  DEDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDS-INSURED-NAME          PIC X(60).
           05  DEDS-FILLER          PIC X(35).
