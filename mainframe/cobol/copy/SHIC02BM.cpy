      * ==================================================================
      * COPYBOOK : SHIC02BM - NORDIC CARGO SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIC02BM.
           05  SHIC-REC-TYPE        PIC X(2).
           05  SHIC-SHIPMENT-NO           PIC X(12).
           05  SHIC-CARGO-REF             PIC X(10).
           05  SHIC-CARGO-CLASS           PIC X(4).
           05  SHIC-STATUS-CODE           PIC X(3).
           05  SHIC-SETTLEMENT-DATE       PIC 9(8).
           05  SHIC-SETTLEMENT-DATE-R REDEFINES SHIC-SETTLEMENT-DATE.
               10  SHIC-YYYY  PIC 9(4).
               10  SHIC-MM    PIC 99.
               10  SHIC-DD    PIC 99.
           05  SHIC-REMARKS               PIC X(120).
           05  SHIC-EXPIRY-DATE           PIC 9(8).
           05  SHIC-EXPIRY-DATE-R REDEFINES SHIC-EXPIRY-DATE.
               10  SHIC-YYYY  PIC 9(4).
               10  SHIC-MM    PIC 99.
               10  SHIC-DD    PIC 99.
           05  SHIC-VESSEL-NAME           PIC X(40).
           05  SHIC-PRIORITY              PIC S9(9) COMP.
           05  SHIC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIC-SURVEYOR-REF          PIC X(12).
           05  SHIC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIC-COUNTRY-CODE          PIC X(2).
           05  SHIC-FILLER          PIC X(26).
