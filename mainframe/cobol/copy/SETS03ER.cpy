      * ==================================================================
      * COPYBOOK : SETS03ER - GULF STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS03ER.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(16).
           05  SETS-CANCELLED-FLAG        PIC X.
           05  SETS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETS-BROKER-REF            PIC X(14).
           05  SETS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETS-CREATED-BY            PIC X(12).
           05  SETS-TREATY-REF            PIC X(12).
           05  SETS-APPROVED-FLAG         PIC X.
           05  SETS-CARGO-CLASS           PIC X(4).
           05  SETS-COUNTRY-CODE          PIC X(2).
           05  SETS-PORT-OF-DISCHARGE     PIC X(5).
           05  SETS-FILLER          PIC X(19).
