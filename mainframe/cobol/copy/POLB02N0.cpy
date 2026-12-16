      * ==================================================================
      * COPYBOOK : POLB02N0 - NORDIC BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB02N0.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(16).
           05  POLB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLB-CANCELLED-FLAG        PIC X.
           05  POLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLB-EXPIRY-DATE           PIC 9(8).
           05  POLB-EXPIRY-DATE-R REDEFINES POLB-EXPIRY-DATE.
               10  POLB-YYYY  PIC 9(4).
               10  POLB-MM    PIC 99.
               10  POLB-DD    PIC 99.
           05  POLB-QUANTITY              PIC S9(9) COMP.
           05  POLB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLB-CARGO-CLASS           PIC X(4).
           05  POLB-FILLER          PIC X(28).
