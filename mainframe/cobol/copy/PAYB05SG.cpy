      * ==================================================================
      * COPYBOOK : PAYB05SG - APAC1BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB05SG.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(16).
           05  PAYB-CARGO-CLASS           PIC X(4).
           05  PAYB-COUNTRY-CODE          PIC X(2).
           05  PAYB-CURRENCY-CODE         PIC X(3).
           05  PAYB-TREATY-REF            PIC X(12).
           05  PAYB-LIEN-FLAG             PIC X.
           05  PAYB-LINE-COUNT            PIC S9(9) COMP.
           05  PAYB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYB-VESSEL-NAME           PIC X(40).
           05  PAYB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYB-FILLER          PIC X(32).
