      * ==================================================================
      * COPYBOOK : INVF01FR - APAC FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF01FR.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(10).
           05  INVF-CURRENCY-CODE         PIC X(3).
           05  INVF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVF-APPROVED-FLAG         PIC X.
           05  INVF-CARGO-CLASS           PIC X(4).
           05  INVF-STATUS-CODE           PIC X(3).
           05  INVF-CONTACT-EMAIL         PIC X(80).
           05  INVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVF-INSURED-NAME          PIC X(60).
           05  INVF-CREATED-BY            PIC X(12).
           05  INVF-FILLER          PIC X(31).
