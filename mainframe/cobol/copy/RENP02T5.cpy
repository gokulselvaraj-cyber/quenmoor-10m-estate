      * ==================================================================
      * COPYBOOK : RENP02T5 - IBERIA PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP02T5.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(12).
           05  RENP-PRIORITY              PIC S9(9) COMP.
           05  RENP-VESSEL-NAME           PIC X(40).
           05  RENP-CURRENCY-CODE         PIC X(3).
           05  RENP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENP-VOYAGE-REF            PIC X(16).
           05  RENP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENP-CARGO-CLASS           PIC X(4).
           05  RENP-FILLER          PIC X(33).
