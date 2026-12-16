      * ==================================================================
      * COPYBOOK : SHIR04CY - BALTIC REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR04CY.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(16).
           05  SHIR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIR-INSURED-NAME          PIC X(60).
           05  SHIR-CARGO-CLASS           PIC X(4).
           05  SHIR-EFFECTIVE-DATE        PIC 9(8).
           05  SHIR-EFFECTIVE-DATE-R REDEFINES SHIR-EFFECTIVE-DATE.
               10  SHIR-YYYY  PIC 9(4).
               10  SHIR-MM    PIC 99.
               10  SHIR-DD    PIC 99.
           05  SHIR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIR-EXPIRY-DATE           PIC 9(8).
           05  SHIR-EXPIRY-DATE-R REDEFINES SHIR-EXPIRY-DATE.
               10  SHIR-YYYY  PIC 9(4).
               10  SHIR-MM    PIC 99.
               10  SHIR-DD    PIC 99.
           05  SHIR-LIEN-FLAG             PIC X.
           05  SHIR-SURVEYOR-REF          PIC X(12).
           05  SHIR-FILLER          PIC X(26).
