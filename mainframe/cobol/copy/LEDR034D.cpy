      * ==================================================================
      * COPYBOOK : LEDR034D - IBERIA REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR034D.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(10).
           05  LEDR-COUNTRY-CODE          PIC X(2).
           05  LEDR-CREATED-TS            PIC X(26).
           05  LEDR-PRIORITY              PIC S9(9) COMP.
           05  LEDR-CANCELLED-FLAG        PIC X.
           05  LEDR-CARGO-CLASS           PIC X(4).
           05  LEDR-APPROVED-FLAG         PIC X.
           05  LEDR-PERIL-CODE            PIC X(4).
           05  LEDR-FILLER          PIC X(29).
