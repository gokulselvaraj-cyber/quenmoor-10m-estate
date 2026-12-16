      * ==================================================================
      * COPYBOOK : INVR008F - REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR008F.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(16).
           05  INVR-LIEN-FLAG             PIC X.
           05  INVR-TREATY-REF            PIC X(12).
           05  INVR-BROKER-REF            PIC X(14).
           05  INVR-CURRENCY-CODE         PIC X(3).
           05  INVR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVR-PORT-OF-LOADING       PIC X(5).
           05  INVR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVR-FILLER          PIC X(31).
