      * ==================================================================
      * COPYBOOK : PAYH00Z4 - EMEA HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH00Z4.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(12).
           05  PAYH-COUNTRY-CODE          PIC X(2).
           05  PAYH-CREATED-BY            PIC X(12).
           05  PAYH-CARGO-CLASS           PIC X(4).
           05  PAYH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYH-PERIL-CODE            PIC X(4).
           05  PAYH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYH-BROKER-REF            PIC X(14).
           05  PAYH-QUANTITY              PIC S9(9) COMP.
           05  PAYH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYH-PRIORITY              PIC S9(9) COMP.
           05  PAYH-VESSEL-NAME           PIC X(40).
           05  PAYH-FILLER          PIC X(32).
