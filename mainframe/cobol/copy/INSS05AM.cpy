      * ==================================================================
      * COPYBOOK : INSS05AM - EMEA1STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS05AM.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-INSURED-NAME          PIC X(60).
           05  INSS-CARGO-CLASS           PIC X(4).
           05  INSS-EFFECTIVE-DATE        PIC 9(8).
           05  INSS-EFFECTIVE-DATE-R REDEFINES INSS-EFFECTIVE-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSS-PORT-OF-DISCHARGE     PIC X(5).
           05  INSS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSS-SURVEYOR-REF          PIC X(12).
           05  INSS-FILLER          PIC X(38).
