      * ==================================================================
      * COPYBOOK : SETR009F - REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR009F.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(10).
           05  SETR-CONTACT-EMAIL         PIC X(80).
           05  SETR-BROKER-REF            PIC X(14).
           05  SETR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETR-VESSEL-NAME           PIC X(40).
           05  SETR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETR-QUANTITY              PIC S9(9) COMP.
           05  SETR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETR-FILLER          PIC X(19).
