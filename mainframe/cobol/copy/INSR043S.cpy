      * ==================================================================
      * COPYBOOK : INSR043S - BALTIC REINSURANCE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR043S.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSTALMENT-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-PORT-OF-DISCHARGE     PIC X(5).
           05  INSR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSR-COUNTRY-CODE          PIC X(2).
           05  INSR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSR-APPROVED-FLAG         PIC X.
           05  INSR-FILLER          PIC X(32).
