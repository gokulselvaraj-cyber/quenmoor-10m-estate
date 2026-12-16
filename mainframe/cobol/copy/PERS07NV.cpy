      * ==================================================================
      * COPYBOOK : PERS07NV - IBERIA1STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS07NV.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(16).
           05  PERS-CREATED-BY            PIC X(12).
           05  PERS-CANCELLED-FLAG        PIC X.
           05  PERS-VESSEL-NAME           PIC X(40).
           05  PERS-INSURED-NAME          PIC X(60).
           05  PERS-VOYAGE-REF            PIC X(16).
           05  PERS-PORT-OF-DISCHARGE     PIC X(5).
           05  PERS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERS-STATUS-CODE           PIC X(3).
           05  PERS-FILLER          PIC X(35).
