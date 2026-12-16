      * ==================================================================
      * COPYBOOK : COML064I - AMER1LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML064I.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(12).
           05  COML-PRIORITY              PIC S9(9) COMP.
           05  COML-COUNTRY-CODE          PIC X(2).
           05  COML-BROKER-REF            PIC X(14).
           05  COML-VOYAGE-REF            PIC X(16).
           05  COML-CARGO-CLASS           PIC X(4).
           05  COML-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COML-INSURED-NAME          PIC X(60).
           05  COML-UPDATED-TS            PIC X(26).
           05  COML-REMARKS               PIC X(120).
           05  COML-PORT-OF-DISCHARGE     PIC X(5).
           05  COML-CANCELLED-FLAG        PIC X.
           05  COML-FILLER          PIC X(34).
