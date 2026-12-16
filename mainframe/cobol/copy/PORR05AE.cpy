      * ==================================================================
      * COPYBOOK : PORR05AE - EMEA1REINSURANCE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORR05AE.
           05  PORR-REC-TYPE        PIC X(2).
           05  PORR-PORT-NO               PIC X(12).
           05  PORR-REINSURANCE-REF       PIC X(12).
           05  PORR-QUANTITY              PIC S9(9) COMP.
           05  PORR-CREATED-TS            PIC X(26).
           05  PORR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORR-PRIORITY              PIC S9(9) COMP.
           05  PORR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORR-FILLER          PIC X(30).
