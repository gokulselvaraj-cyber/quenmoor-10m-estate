      * ==================================================================
      * COPYBOOK : DEDP038V - IBERIA PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP038V.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(16).
           05  DEDP-CURRENCY-CODE         PIC X(3).
           05  DEDP-CREATED-BY            PIC X(12).
           05  DEDP-UPDATED-TS            PIC X(26).
           05  DEDP-COUNTRY-CODE          PIC X(2).
           05  DEDP-BROKER-REF            PIC X(14).
           05  DEDP-TREATY-REF            PIC X(12).
           05  DEDP-CARGO-CLASS           PIC X(4).
           05  DEDP-STATUS-CODE           PIC X(3).
           05  DEDP-QUANTITY              PIC S9(9) COMP.
           05  DEDP-SURVEYOR-REF          PIC X(12).
           05  DEDP-FILLER          PIC X(23).
