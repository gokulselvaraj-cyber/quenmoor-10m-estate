      * ==================================================================
      * COPYBOOK : PRER00PH - EMEA REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER00PH.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(16).
           05  PRER-PERIL-CODE            PIC X(4).
           05  PRER-PORT-OF-LOADING       PIC X(5).
           05  PRER-BROKER-REF            PIC X(14).
           05  PRER-APPROVED-FLAG         PIC X.
           05  PRER-CREATED-BY            PIC X(12).
           05  PRER-CARGO-CLASS           PIC X(4).
           05  PRER-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PRER-FILLER          PIC X(21).
