      * ==================================================================
      * COPYBOOK : PAYF05A4 - EMEA1FLEET PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYF05A4.
           05  PAYF-REC-TYPE        PIC X(2).
           05  PAYF-PAYMENT-NO            PIC X(12).
           05  PAYF-FLEET-REF             PIC X(10).
           05  PAYF-TREATY-REF            PIC X(12).
           05  PAYF-UPDATED-TS            PIC X(26).
           05  PAYF-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYF-REMARKS               PIC X(120).
           05  PAYF-STATUS-CODE           PIC X(3).
           05  PAYF-SETTLEMENT-DATE       PIC 9(8).
           05  PAYF-SETTLEMENT-DATE-R REDEFINES PAYF-SETTLEMENT-DATE.
               10  PAYF-YYYY  PIC 9(4).
               10  PAYF-MM    PIC 99.
               10  PAYF-DD    PIC 99.
           05  PAYF-CARGO-CLASS           PIC X(4).
           05  PAYF-INSURED-NAME          PIC X(60).
           05  PAYF-EFFECTIVE-DATE        PIC 9(8).
           05  PAYF-EFFECTIVE-DATE-R REDEFINES PAYF-EFFECTIVE-DATE.
               10  PAYF-YYYY  PIC 9(4).
               10  PAYF-MM    PIC 99.
               10  PAYF-DD    PIC 99.
           05  PAYF-FILLER          PIC X(20).
