      * ==================================================================
      * COPYBOOK : RESR02U7 - IBERIA REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR02U7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(10).
           05  RESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESR-CARGO-CLASS           PIC X(4).
           05  RESR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESR-PORT-OF-LOADING       PIC X(5).
           05  RESR-VOYAGE-REF            PIC X(16).
           05  RESR-SURVEYOR-REF          PIC X(12).
           05  RESR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESR-FILLER          PIC X(23).
