      * ==================================================================
      * COPYBOOK : EXCR0351 - IBERIA REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR0351.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-CARGO-CLASS           PIC X(4).
           05  EXCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCR-EFFECTIVE-DATE        PIC 9(8).
           05  EXCR-EFFECTIVE-DATE-R REDEFINES EXCR-EFFECTIVE-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-BROKER-REF            PIC X(14).
           05  EXCR-SETTLEMENT-DATE       PIC 9(8).
           05  EXCR-SETTLEMENT-DATE-R REDEFINES EXCR-SETTLEMENT-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-FILLER          PIC X(29).
