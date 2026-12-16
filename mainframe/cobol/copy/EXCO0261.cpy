      * ==================================================================
      * COPYBOOK : EXCO0261 - AMER OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO0261.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(12).
           05  EXCO-PORT-OF-LOADING       PIC X(5).
           05  EXCO-EFFECTIVE-DATE        PIC 9(8).
           05  EXCO-EFFECTIVE-DATE-R REDEFINES EXCO-EFFECTIVE-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-CARGO-CLASS           PIC X(4).
           05  EXCO-INSURED-NAME          PIC X(60).
           05  EXCO-CANCELLED-FLAG        PIC X.
           05  EXCO-TREATY-REF            PIC X(12).
           05  EXCO-VESSEL-NAME           PIC X(40).
           05  EXCO-BROKER-REF            PIC X(14).
           05  EXCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCO-VOYAGE-REF            PIC X(16).
           05  EXCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCO-CREATED-TS            PIC X(26).
           05  EXCO-FILLER          PIC X(17).
