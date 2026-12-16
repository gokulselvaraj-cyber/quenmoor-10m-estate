      * ==================================================================
      * COPYBOOK : WARM03IB - GULF MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM03IB.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(10).
           05  WARM-PORT-OF-LOADING       PIC X(5).
           05  WARM-UPDATED-TS            PIC X(26).
           05  WARM-PERIL-CODE            PIC X(4).
           05  WARM-REMARKS               PIC X(120).
           05  WARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-CARGO-CLASS           PIC X(4).
           05  WARM-BROKER-REF            PIC X(14).
           05  WARM-SURVEYOR-REF          PIC X(12).
           05  WARM-CONTACT-EMAIL         PIC X(80).
           05  WARM-PORT-OF-DISCHARGE     PIC X(5).
           05  WARM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARM-FILLER          PIC X(27).
