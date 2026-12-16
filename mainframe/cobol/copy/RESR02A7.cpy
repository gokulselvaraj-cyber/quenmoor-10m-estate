      * ==================================================================
      * COPYBOOK : RESR02A7 - NORDIC REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR02A7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(12).
           05  RESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESR-QUANTITY              PIC S9(9) COMP.
           05  RESR-PORT-OF-DISCHARGE     PIC X(5).
           05  RESR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESR-PORT-OF-LOADING       PIC X(5).
           05  RESR-COUNTRY-CODE          PIC X(2).
           05  RESR-CARGO-CLASS           PIC X(4).
           05  RESR-CREATED-BY            PIC X(12).
           05  RESR-FILLER          PIC X(23).
