      * ==================================================================
      * COPYBOOK : WART04AN - BALTIC TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART04AN.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(10).
           05  WART-VESSEL-NAME           PIC X(40).
           05  WART-CARGO-CLASS           PIC X(4).
           05  WART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WART-PORT-OF-DISCHARGE     PIC X(5).
           05  WART-CURRENCY-CODE         PIC X(3).
           05  WART-COUNTRY-CODE          PIC X(2).
           05  WART-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WART-PRIORITY              PIC S9(9) COMP.
           05  WART-QUANTITY              PIC S9(9) COMP.
           05  WART-PORT-OF-LOADING       PIC X(5).
           05  WART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WART-CREATED-TS            PIC X(26).
           05  WART-FILLER          PIC X(39).
