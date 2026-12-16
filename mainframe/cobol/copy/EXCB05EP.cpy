      * ==================================================================
      * COPYBOOK : EXCB05EP - EMEA1BROKER EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB05EP.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCLUSION-NO          PIC X(12).
           05  EXCB-BROKER-REF            PIC X(10).
           05  EXCB-CURRENCY-CODE         PIC X(3).
           05  EXCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-PRIORITY              PIC S9(9) COMP.
           05  EXCB-FILLER          PIC X(17).
