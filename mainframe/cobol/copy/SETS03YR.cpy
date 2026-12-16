      * ==================================================================
      * COPYBOOK : SETS03YR - BALTIC STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS03YR.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(12).
           05  SETS-CURRENCY-CODE         PIC X(3).
           05  SETS-STATUS-CODE           PIC X(3).
           05  SETS-UPDATED-TS            PIC X(26).
           05  SETS-APPROVED-FLAG         PIC X.
           05  SETS-CARGO-CLASS           PIC X(4).
           05  SETS-CANCELLED-FLAG        PIC X.
           05  SETS-VOYAGE-REF            PIC X(16).
           05  SETS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETS-COUNTRY-CODE          PIC X(2).
           05  SETS-PORT-OF-DISCHARGE     PIC X(5).
           05  SETS-QUANTITY              PIC S9(9) COMP.
           05  SETS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETS-FILLER          PIC X(19).
