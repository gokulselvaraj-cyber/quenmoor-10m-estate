      * ==================================================================
      * COPYBOOK : LIMI02V2 - IBERIA INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI02V2.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(12).
           05  LIMI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMI-BROKER-REF            PIC X(14).
           05  LIMI-SURVEYOR-REF          PIC X(12).
           05  LIMI-CREATED-BY            PIC X(12).
           05  LIMI-VESSEL-NAME           PIC X(40).
           05  LIMI-REMARKS               PIC X(120).
           05  LIMI-UPDATED-TS            PIC X(26).
           05  LIMI-INSURED-NAME          PIC X(60).
           05  LIMI-CANCELLED-FLAG        PIC X.
           05  LIMI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMI-SETTLEMENT-DATE       PIC 9(8).
           05  LIMI-SETTLEMENT-DATE-R REDEFINES LIMI-SETTLEMENT-DATE.
               10  LIMI-YYYY  PIC 9(4).
               10  LIMI-MM    PIC 99.
               10  LIMI-DD    PIC 99.
           05  LIMI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMI-FILLER          PIC X(30).
