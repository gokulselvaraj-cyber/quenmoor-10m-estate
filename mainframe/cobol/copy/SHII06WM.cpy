      * ==================================================================
      * COPYBOOK : SHII06WM - NORDIC1INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII06WM.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(12).
           05  SHII-STATUS-CODE           PIC X(3).
           05  SHII-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHII-INSURED-NAME          PIC X(60).
           05  SHII-SURVEYOR-REF          PIC X(12).
           05  SHII-CREATED-TS            PIC X(26).
           05  SHII-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHII-VESSEL-NAME           PIC X(40).
           05  SHII-CANCELLED-FLAG        PIC X.
           05  SHII-COUNTRY-CODE          PIC X(2).
           05  SHII-FILLER          PIC X(38).
