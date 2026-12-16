      * ==================================================================
      * COPYBOOK : SHIR060Y - APAC1REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR060Y.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(16).
           05  SHIR-VOYAGE-REF            PIC X(16).
           05  SHIR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIR-APPROVED-FLAG         PIC X.
           05  SHIR-EFFECTIVE-DATE        PIC 9(8).
           05  SHIR-EFFECTIVE-DATE-R REDEFINES SHIR-EFFECTIVE-DATE.
               10  SHIR-YYYY  PIC 9(4).
               10  SHIR-MM    PIC 99.
               10  SHIR-DD    PIC 99.
           05  SHIR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIR-PRIORITY              PIC S9(9) COMP.
           05  SHIR-UPDATED-TS            PIC X(26).
           05  SHIR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIR-CREATED-BY            PIC X(12).
           05  SHIR-FILLER          PIC X(26).
