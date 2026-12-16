      * ==================================================================
      * COPYBOOK : VESC062P - APAC1CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC062P.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(12).
           05  VESC-COUNTRY-CODE          PIC X(2).
           05  VESC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESC-REMARKS               PIC X(120).
           05  VESC-EXPIRY-DATE           PIC 9(8).
           05  VESC-EXPIRY-DATE-R REDEFINES VESC-EXPIRY-DATE.
               10  VESC-YYYY  PIC 9(4).
               10  VESC-MM    PIC 99.
               10  VESC-DD    PIC 99.
           05  VESC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESC-PRIORITY              PIC S9(9) COMP.
           05  VESC-SETTLEMENT-DATE       PIC 9(8).
           05  VESC-SETTLEMENT-DATE-R REDEFINES VESC-SETTLEMENT-DATE.
               10  VESC-YYYY  PIC 9(4).
               10  VESC-MM    PIC 99.
               10  VESC-DD    PIC 99.
           05  VESC-APPROVED-FLAG         PIC X.
           05  VESC-UPDATED-TS            PIC X(26).
           05  VESC-FILLER          PIC X(17).
