      * ==================================================================
      * COPYBOOK : RATF05US - APAC1FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF05US.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(12).
           05  RATF-CARGO-CLASS           PIC X(4).
           05  RATF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATF-VESSEL-NAME           PIC X(40).
           05  RATF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATF-PERIL-CODE            PIC X(4).
           05  RATF-VOYAGE-REF            PIC X(16).
           05  RATF-UPDATED-TS            PIC X(26).
           05  RATF-FILLER          PIC X(20).
