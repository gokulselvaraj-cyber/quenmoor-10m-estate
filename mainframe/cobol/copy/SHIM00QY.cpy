      * ==================================================================
      * COPYBOOK : SHIM00QY - EMEA MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM00QY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(12).
           05  SHIM-STATUS-CODE           PIC X(3).
           05  SHIM-BROKER-REF            PIC X(14).
           05  SHIM-REMARKS               PIC X(120).
           05  SHIM-CARGO-CLASS           PIC X(4).
           05  SHIM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIM-SURVEYOR-REF          PIC X(12).
           05  SHIM-EXPIRY-DATE           PIC 9(8).
           05  SHIM-EXPIRY-DATE-R REDEFINES SHIM-EXPIRY-DATE.
               10  SHIM-YYYY  PIC 9(4).
               10  SHIM-MM    PIC 99.
               10  SHIM-DD    PIC 99.
           05  SHIM-UPDATED-TS            PIC X(26).
           05  SHIM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIM-CREATED-BY            PIC X(12).
           05  SHIM-FILLER          PIC X(26).
