      * ==================================================================
      * COPYBOOK : CERO000N - OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO000N.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(10).
           05  CERO-BROKER-REF            PIC X(14).
           05  CERO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERO-VESSEL-NAME           PIC X(40).
           05  CERO-CREATED-TS            PIC X(26).
           05  CERO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERO-CARGO-CLASS           PIC X(4).
           05  CERO-UPDATED-TS            PIC X(26).
           05  CERO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERO-FILLER          PIC X(39).
