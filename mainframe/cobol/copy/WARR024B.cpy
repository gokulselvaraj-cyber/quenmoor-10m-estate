      * ==================================================================
      * COPYBOOK : WARR024B - AMER REINSURANCE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARR024B.
           05  WARR-REC-TYPE        PIC X(2).
           05  WARR-WARRANTY-NO           PIC X(12).
           05  WARR-REINSURANCE-REF       PIC X(10).
           05  WARR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARR-PERIL-CODE            PIC X(4).
           05  WARR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARR-PORT-OF-LOADING       PIC X(5).
           05  WARR-REMARKS               PIC X(120).
           05  WARR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARR-FILLER          PIC X(27).
