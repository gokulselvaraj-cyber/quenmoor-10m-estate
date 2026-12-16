      * ==================================================================
      * COPYBOOK : RENL00MT - EMEA LIABILITY RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENL00MT.
           05  RENL-REC-TYPE        PIC X(2).
           05  RENL-RENEWAL-NO            PIC X(12).
           05  RENL-LIABILITY-REF         PIC X(12).
           05  RENL-VOYAGE-REF            PIC X(16).
           05  RENL-CARGO-CLASS           PIC X(4).
           05  RENL-REMARKS               PIC X(120).
           05  RENL-STATUS-CODE           PIC X(3).
           05  RENL-PORT-OF-LOADING       PIC X(5).
           05  RENL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENL-PORT-OF-DISCHARGE     PIC X(5).
           05  RENL-SETTLEMENT-DATE       PIC 9(8).
           05  RENL-SETTLEMENT-DATE-R REDEFINES RENL-SETTLEMENT-DATE.
               10  RENL-YYYY  PIC 9(4).
               10  RENL-MM    PIC 99.
               10  RENL-DD    PIC 99.
           05  RENL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENL-FILLER          PIC X(21).
