      * ==================================================================
      * COPYBOOK : SHIL05DM - EMEA1LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL05DM.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(12).
           05  SHIL-CARGO-CLASS           PIC X(4).
           05  SHIL-CANCELLED-FLAG        PIC X.
           05  SHIL-BROKER-REF            PIC X(14).
           05  SHIL-QUANTITY              PIC S9(9) COMP.
           05  SHIL-UPDATED-TS            PIC X(26).
           05  SHIL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIL-STATUS-CODE           PIC X(3).
           05  SHIL-INSURED-NAME          PIC X(60).
           05  SHIL-FILLER          PIC X(26).
