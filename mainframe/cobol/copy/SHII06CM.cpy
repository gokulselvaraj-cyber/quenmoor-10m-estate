      * ==================================================================
      * COPYBOOK : SHII06CM - AMER1INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII06CM.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(12).
           05  SHII-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHII-STATUS-CODE           PIC X(3).
           05  SHII-INSURED-NAME          PIC X(60).
           05  SHII-APPROVED-FLAG         PIC X.
           05  SHII-QUANTITY              PIC S9(9) COMP.
           05  SHII-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHII-SURVEYOR-REF          PIC X(12).
           05  SHII-UPDATED-TS            PIC X(26).
           05  SHII-FILLER          PIC X(38).
