      * ==================================================================
      * COPYBOOK : WART07MN - IBERIA1TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART07MN.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(10).
           05  WART-VESSEL-NAME           PIC X(40).
           05  WART-INSURED-NAME          PIC X(60).
           05  WART-PERIL-CODE            PIC X(4).
           05  WART-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WART-EXPIRY-DATE           PIC 9(8).
           05  WART-EXPIRY-DATE-R REDEFINES WART-EXPIRY-DATE.
               10  WART-YYYY  PIC 9(4).
               10  WART-MM    PIC 99.
               10  WART-DD    PIC 99.
           05  WART-VOYAGE-REF            PIC X(16).
           05  WART-CARGO-CLASS           PIC X(4).
           05  WART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WART-FILLER          PIC X(39).
