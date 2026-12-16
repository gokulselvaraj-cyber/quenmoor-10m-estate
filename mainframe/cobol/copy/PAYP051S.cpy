      * ==================================================================
      * COPYBOOK : PAYP051S - EMEA1PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP051S.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(10).
           05  PAYP-TREATY-REF            PIC X(12).
           05  PAYP-PORT-OF-LOADING       PIC X(5).
           05  PAYP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYP-CARGO-CLASS           PIC X(4).
           05  PAYP-PERIL-CODE            PIC X(4).
           05  PAYP-QUANTITY              PIC S9(9) COMP.
           05  PAYP-FILLER          PIC X(32).
