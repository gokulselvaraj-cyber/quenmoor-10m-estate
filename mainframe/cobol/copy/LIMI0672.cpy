      * ==================================================================
      * COPYBOOK : LIMI0672 - AMER1INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI0672.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(10).
           05  LIMI-COUNTRY-CODE          PIC X(2).
           05  LIMI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMI-APPROVED-FLAG         PIC X.
           05  LIMI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMI-PORT-OF-LOADING       PIC X(5).
           05  LIMI-CREATED-BY            PIC X(12).
           05  LIMI-INSURED-NAME          PIC X(60).
           05  LIMI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMI-VESSEL-NAME           PIC X(40).
           05  LIMI-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMI-BROKER-REF            PIC X(14).
           05  LIMI-FILLER          PIC X(30).
