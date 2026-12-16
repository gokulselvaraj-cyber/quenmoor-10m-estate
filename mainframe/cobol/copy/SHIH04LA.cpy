      * ==================================================================
      * COPYBOOK : SHIH04LA - LEVANT HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH04LA.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(10).
           05  SHIH-VOYAGE-REF            PIC X(16).
           05  SHIH-VESSEL-NAME           PIC X(40).
           05  SHIH-CREATED-BY            PIC X(12).
           05  SHIH-UPDATED-TS            PIC X(26).
           05  SHIH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIH-LIEN-FLAG             PIC X.
           05  SHIH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIH-INSURED-NAME          PIC X(60).
           05  SHIH-CURRENCY-CODE         PIC X(3).
           05  SHIH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIH-FILLER          PIC X(38).
