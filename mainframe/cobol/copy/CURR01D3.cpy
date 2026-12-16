      * ==================================================================
      * COPYBOOK : CURR01D3 - APAC REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR01D3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(16).
           05  CURR-CURRENCY-CODE         PIC X(3).
           05  CURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURR-VESSEL-NAME           PIC X(40).
           05  CURR-PERIL-CODE            PIC X(4).
           05  CURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-FILLER          PIC X(31).
