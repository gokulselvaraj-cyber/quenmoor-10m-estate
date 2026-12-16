      * ==================================================================
      * COPYBOOK : SALS0209 - AMER STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS0209.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(10).
           05  SALS-CREATED-BY            PIC X(12).
           05  SALS-INSURED-NAME          PIC X(60).
           05  SALS-CARGO-CLASS           PIC X(4).
           05  SALS-CREATED-TS            PIC X(26).
           05  SALS-SURVEYOR-REF          PIC X(12).
           05  SALS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALS-PORT-OF-DISCHARGE     PIC X(5).
           05  SALS-PORT-OF-LOADING       PIC X(5).
           05  SALS-CANCELLED-FLAG        PIC X.
           05  SALS-FILLER          PIC X(25).
