      * ==================================================================
      * COPYBOOK : RECI0348 - IBERIA INLAND RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI0348.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECOVERY-NO           PIC X(12).
           05  RECI-INLAND-REF            PIC X(10).
           05  RECI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECI-CREATED-BY            PIC X(12).
           05  RECI-CURRENCY-CODE         PIC X(3).
           05  RECI-LIEN-FLAG             PIC X.
           05  RECI-CREATED-TS            PIC X(26).
           05  RECI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECI-CARGO-CLASS           PIC X(4).
           05  RECI-PORT-OF-DISCHARGE     PIC X(5).
           05  RECI-COUNTRY-CODE          PIC X(2).
           05  RECI-FILLER          PIC X(24).
