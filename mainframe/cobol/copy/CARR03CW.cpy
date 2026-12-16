      * ==================================================================
      * COPYBOOK : CARR03CW - GULF REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR03CW.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(12).
           05  CARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARR-VOYAGE-REF            PIC X(16).
           05  CARR-CARGO-CLASS           PIC X(4).
           05  CARR-COUNTRY-CODE          PIC X(2).
           05  CARR-STATUS-CODE           PIC X(3).
           05  CARR-TREATY-REF            PIC X(12).
           05  CARR-INSURED-NAME          PIC X(60).
           05  CARR-QUANTITY              PIC S9(9) COMP.
           05  CARR-FILLER          PIC X(24).
