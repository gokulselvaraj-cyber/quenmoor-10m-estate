      * ==================================================================
      * COPYBOOK : PAYR04MS - LEVANT REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR04MS.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(16).
           05  PAYR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYR-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYR-CURRENCY-CODE         PIC X(3).
           05  PAYR-STATUS-CODE           PIC X(3).
           05  PAYR-VESSEL-NAME           PIC X(40).
           05  PAYR-VOYAGE-REF            PIC X(16).
           05  PAYR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYR-INSURED-NAME          PIC X(60).
           05  PAYR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYR-FILLER          PIC X(20).
