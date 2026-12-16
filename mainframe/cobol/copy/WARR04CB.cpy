      * ==================================================================
      * COPYBOOK : WARR04CB - BALTIC REINSURANCE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARR04CB.
           05  WARR-REC-TYPE        PIC X(2).
           05  WARR-WARRANTY-NO           PIC X(12).
           05  WARR-REINSURANCE-REF       PIC X(16).
           05  WARR-CURRENCY-CODE         PIC X(3).
           05  WARR-UPDATED-TS            PIC X(26).
           05  WARR-VOYAGE-REF            PIC X(16).
           05  WARR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARR-CARGO-CLASS           PIC X(4).
           05  WARR-SURVEYOR-REF          PIC X(12).
           05  WARR-SETTLEMENT-DATE       PIC 9(8).
           05  WARR-SETTLEMENT-DATE-R REDEFINES WARR-SETTLEMENT-DATE.
               10  WARR-YYYY  PIC 9(4).
               10  WARR-MM    PIC 99.
               10  WARR-DD    PIC 99.
           05  WARR-FILLER          PIC X(27).
