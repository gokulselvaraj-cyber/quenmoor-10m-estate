      * ==================================================================
      * COPYBOOK : SHIR04WY - LEVANT REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR04WY.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(16).
           05  SHIR-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIR-SETTLEMENT-DATE       PIC 9(8).
           05  SHIR-SETTLEMENT-DATE-R REDEFINES SHIR-SETTLEMENT-DATE.
               10  SHIR-YYYY  PIC 9(4).
               10  SHIR-MM    PIC 99.
               10  SHIR-DD    PIC 99.
           05  SHIR-STATUS-CODE           PIC X(3).
           05  SHIR-CREATED-BY            PIC X(12).
           05  SHIR-CURRENCY-CODE         PIC X(3).
           05  SHIR-INSURED-NAME          PIC X(60).
           05  SHIR-PRIORITY              PIC S9(9) COMP.
           05  SHIR-PORT-OF-LOADING       PIC X(5).
           05  SHIR-VOYAGE-REF            PIC X(16).
           05  SHIR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIR-CONTACT-EMAIL         PIC X(80).
           05  SHIR-FILLER          PIC X(26).
