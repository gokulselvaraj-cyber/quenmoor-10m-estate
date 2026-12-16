      * ==================================================================
      * COPYBOOK : ROUR03QC - GULF REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR03QC.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(10).
           05  ROUR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUR-CARGO-CLASS           PIC X(4).
           05  ROUR-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUR-CANCELLED-FLAG        PIC X.
           05  ROUR-CREATED-TS            PIC X(26).
           05  ROUR-CURRENCY-CODE         PIC X(3).
           05  ROUR-PERIL-CODE            PIC X(4).
           05  ROUR-VOYAGE-REF            PIC X(16).
           05  ROUR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUR-CONTACT-EMAIL         PIC X(80).
           05  ROUR-FILLER          PIC X(28).
