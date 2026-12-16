      * ==================================================================
      * COPYBOOK : INVR04OF - LEVANT REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR04OF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(16).
           05  INVR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVR-PORT-OF-LOADING       PIC X(5).
           05  INVR-CURRENCY-CODE         PIC X(3).
           05  INVR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVR-SURVEYOR-REF          PIC X(12).
           05  INVR-VESSEL-NAME           PIC X(40).
           05  INVR-UPDATED-TS            PIC X(26).
           05  INVR-LINE-COUNT            PIC S9(9) COMP.
           05  INVR-FILLER          PIC X(31).
