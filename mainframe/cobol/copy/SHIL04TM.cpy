      * ==================================================================
      * COPYBOOK : SHIL04TM - LEVANT LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL04TM.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(12).
           05  SHIL-CREATED-TS            PIC X(26).
           05  SHIL-LINE-COUNT            PIC S9(9) COMP.
           05  SHIL-CARGO-CLASS           PIC X(4).
           05  SHIL-SURVEYOR-REF          PIC X(12).
           05  SHIL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIL-REMARKS               PIC X(120).
           05  SHIL-EXPIRY-DATE           PIC 9(8).
           05  SHIL-EXPIRY-DATE-R REDEFINES SHIL-EXPIRY-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-CREATED-BY            PIC X(12).
           05  SHIL-COUNTRY-CODE          PIC X(2).
           05  SHIL-PORT-OF-LOADING       PIC X(5).
           05  SHIL-FILLER          PIC X(26).
