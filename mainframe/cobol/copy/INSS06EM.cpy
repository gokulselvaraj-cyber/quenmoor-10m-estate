      * ==================================================================
      * COPYBOOK : INSS06EM - AMER1STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS06EM.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-INSURED-NAME          PIC X(60).
           05  INSS-VESSEL-NAME           PIC X(40).
           05  INSS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSS-VOYAGE-REF            PIC X(16).
           05  INSS-LIEN-FLAG             PIC X.
           05  INSS-APPROVED-FLAG         PIC X.
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-FILLER          PIC X(38).
