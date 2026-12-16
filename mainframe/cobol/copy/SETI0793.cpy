      * ==================================================================
      * COPYBOOK : SETI0793 - IBERIA1INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI0793.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(16).
           05  SETI-VESSEL-NAME           PIC X(40).
           05  SETI-CREATED-TS            PIC X(26).
           05  SETI-PORT-OF-LOADING       PIC X(5).
           05  SETI-INSURED-NAME          PIC X(60).
           05  SETI-CONTACT-EMAIL         PIC X(80).
           05  SETI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETI-FILLER          PIC X(31).
