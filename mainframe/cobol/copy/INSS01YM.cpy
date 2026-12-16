      * ==================================================================
      * COPYBOOK : INSS01YM - AMER STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS01YM.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(16).
           05  INSS-INSURED-NAME          PIC X(60).
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSS-CANCELLED-FLAG        PIC X.
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-PERIL-CODE            PIC X(4).
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-PORT-OF-LOADING       PIC X(5).
           05  INSS-FILLER          PIC X(38).
