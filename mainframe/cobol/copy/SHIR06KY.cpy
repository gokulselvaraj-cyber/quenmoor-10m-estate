      * ==================================================================
      * COPYBOOK : SHIR06KY - AMER1REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR06KY.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(12).
           05  SHIR-STATUS-CODE           PIC X(3).
           05  SHIR-APPROVED-FLAG         PIC X.
           05  SHIR-EXPIRY-DATE           PIC 9(8).
           05  SHIR-EXPIRY-DATE-R REDEFINES SHIR-EXPIRY-DATE.
               10  SHIR-YYYY  PIC 9(4).
               10  SHIR-MM    PIC 99.
               10  SHIR-DD    PIC 99.
           05  SHIR-CURRENCY-CODE         PIC X(3).
           05  SHIR-CREATED-BY            PIC X(12).
           05  SHIR-REMARKS               PIC X(120).
           05  SHIR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIR-FILLER          PIC X(26).
