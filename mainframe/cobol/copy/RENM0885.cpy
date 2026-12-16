      * ==================================================================
      * COPYBOOK : RENM0885 - GULF1MARINE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENM0885.
           05  RENM-REC-TYPE        PIC X(2).
           05  RENM-RENEWAL-NO            PIC X(12).
           05  RENM-MARINE-REF            PIC X(16).
           05  RENM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENM-VESSEL-NAME           PIC X(40).
           05  RENM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENM-CANCELLED-FLAG        PIC X.
           05  RENM-CARGO-CLASS           PIC X(4).
           05  RENM-QUANTITY              PIC S9(9) COMP.
           05  RENM-CREATED-BY            PIC X(12).
           05  RENM-CURRENCY-CODE         PIC X(3).
           05  RENM-PERIL-CODE            PIC X(4).
           05  RENM-FILLER          PIC X(21).
