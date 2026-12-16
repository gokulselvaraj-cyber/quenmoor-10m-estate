      * ==================================================================
      * COPYBOOK : LINS03A6 - IBERIA STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS03A6.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(10).
           05  LINS-INSURED-NAME          PIC X(60).
           05  LINS-VOYAGE-REF            PIC X(16).
           05  LINS-REMARKS               PIC X(120).
           05  LINS-SURVEYOR-REF          PIC X(12).
           05  LINS-CURRENCY-CODE         PIC X(3).
           05  LINS-PRIORITY              PIC S9(9) COMP.
           05  LINS-PORT-OF-LOADING       PIC X(5).
           05  LINS-QUANTITY              PIC S9(9) COMP.
           05  LINS-CREATED-TS            PIC X(26).
           05  LINS-CANCELLED-FLAG        PIC X.
           05  LINS-BROKER-REF            PIC X(14).
           05  LINS-FILLER          PIC X(22).
