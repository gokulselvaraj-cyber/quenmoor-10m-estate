      * ==================================================================
      * COPYBOOK : SHIR00GY - REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR00GY.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(16).
           05  SHIR-CREATED-TS            PIC X(26).
           05  SHIR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIR-EFFECTIVE-DATE        PIC 9(8).
           05  SHIR-EFFECTIVE-DATE-R REDEFINES SHIR-EFFECTIVE-DATE.
               10  SHIR-YYYY  PIC 9(4).
               10  SHIR-MM    PIC 99.
               10  SHIR-DD    PIC 99.
           05  SHIR-PRIORITY              PIC S9(9) COMP.
           05  SHIR-CONTACT-EMAIL         PIC X(80).
           05  SHIR-CANCELLED-FLAG        PIC X.
           05  SHIR-SURVEYOR-REF          PIC X(12).
           05  SHIR-PERIL-CODE            PIC X(4).
           05  SHIR-FILLER          PIC X(26).
