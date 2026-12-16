      * ==================================================================
      * COPYBOOK : INSS046M - BALTIC STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS046M.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(10).
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-TREATY-REF            PIC X(12).
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-CURRENCY-CODE         PIC X(3).
           05  INSS-PRIORITY              PIC S9(9) COMP.
           05  INSS-PORT-OF-LOADING       PIC X(5).
           05  INSS-PORT-OF-DISCHARGE     PIC X(5).
           05  INSS-BROKER-REF            PIC X(14).
           05  INSS-FILLER          PIC X(38).
