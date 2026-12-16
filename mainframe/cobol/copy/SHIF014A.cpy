      * ==================================================================
      * COPYBOOK : SHIF014A - APAC FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF014A.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(10).
           05  SHIF-LIEN-FLAG             PIC X.
           05  SHIF-COUNTRY-CODE          PIC X(2).
           05  SHIF-CREATED-TS            PIC X(26).
           05  SHIF-PRIORITY              PIC S9(9) COMP.
           05  SHIF-UPDATED-TS            PIC X(26).
           05  SHIF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIF-VESSEL-NAME           PIC X(40).
           05  SHIF-PORT-OF-LOADING       PIC X(5).
           05  SHIF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIF-FILLER          PIC X(26).
