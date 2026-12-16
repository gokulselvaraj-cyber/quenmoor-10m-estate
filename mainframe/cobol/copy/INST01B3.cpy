      * ==================================================================
      * COPYBOOK : INST01B3 - APAC TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST01B3.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(16).
           05  INST-INSURED-NAME          PIC X(60).
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-CURRENCY-CODE         PIC X(3).
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-BROKER-REF            PIC X(14).
           05  INST-FILLER          PIC X(31).
