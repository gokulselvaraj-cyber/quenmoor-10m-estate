      * ==================================================================
      * COPYBOOK : PAYH05F4 - EMEA1HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH05F4.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(10).
           05  PAYH-CARGO-CLASS           PIC X(4).
           05  PAYH-VESSEL-NAME           PIC X(40).
           05  PAYH-CREATED-BY            PIC X(12).
           05  PAYH-EXPIRY-DATE           PIC 9(8).
           05  PAYH-EXPIRY-DATE-R REDEFINES PAYH-EXPIRY-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-STATUS-CODE           PIC X(3).
           05  PAYH-BROKER-REF            PIC X(14).
           05  PAYH-CANCELLED-FLAG        PIC X.
           05  PAYH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYH-PORT-OF-LOADING       PIC X(5).
           05  PAYH-PRIORITY              PIC S9(9) COMP.
           05  PAYH-FILLER          PIC X(32).
