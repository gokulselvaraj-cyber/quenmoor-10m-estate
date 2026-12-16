      * ==================================================================
      * COPYBOOK : RATO01GG - APAC OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO01GG.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(12).
           05  RATO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATO-QUANTITY              PIC S9(9) COMP.
           05  RATO-PRIORITY              PIC S9(9) COMP.
           05  RATO-TREATY-REF            PIC X(12).
           05  RATO-SURVEYOR-REF          PIC X(12).
           05  RATO-CARGO-CLASS           PIC X(4).
           05  RATO-STATUS-CODE           PIC X(3).
           05  RATO-UPDATED-TS            PIC X(26).
           05  RATO-COUNTRY-CODE          PIC X(2).
           05  RATO-BROKER-REF            PIC X(14).
           05  RATO-FILLER          PIC X(32).
