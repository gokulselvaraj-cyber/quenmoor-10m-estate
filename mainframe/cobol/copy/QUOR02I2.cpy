      * ==================================================================
      * COPYBOOK : QUOR02I2 - NORDIC REINSURANCE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOR02I2.
           05  QUOR-REC-TYPE        PIC X(2).
           05  QUOR-QUOTE-NO              PIC X(12).
           05  QUOR-REINSURANCE-REF       PIC X(16).
           05  QUOR-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOR-PORT-OF-LOADING       PIC X(5).
           05  QUOR-CREATED-TS            PIC X(26).
           05  QUOR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOR-CREATED-BY            PIC X(12).
           05  QUOR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOR-VOYAGE-REF            PIC X(16).
           05  QUOR-FILLER          PIC X(18).
