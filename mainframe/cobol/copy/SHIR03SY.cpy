      * ==================================================================
      * COPYBOOK : SHIR03SY - GULF REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR03SY.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(16).
           05  SHIR-REMARKS               PIC X(120).
           05  SHIR-STATUS-CODE           PIC X(3).
           05  SHIR-PERIL-CODE            PIC X(4).
           05  SHIR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIR-SURVEYOR-REF          PIC X(12).
           05  SHIR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIR-QUANTITY              PIC S9(9) COMP.
           05  SHIR-FILLER          PIC X(26).
