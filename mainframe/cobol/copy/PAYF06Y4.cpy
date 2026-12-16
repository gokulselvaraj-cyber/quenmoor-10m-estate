      * ==================================================================
      * COPYBOOK : PAYF06Y4 - NORDIC1FLEET PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYF06Y4.
           05  PAYF-REC-TYPE        PIC X(2).
           05  PAYF-PAYMENT-NO            PIC X(12).
           05  PAYF-FLEET-REF             PIC X(16).
           05  PAYF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYF-CONTACT-EMAIL         PIC X(80).
           05  PAYF-PORT-OF-LOADING       PIC X(5).
           05  PAYF-INSURED-NAME          PIC X(60).
           05  PAYF-PERIL-CODE            PIC X(4).
           05  PAYF-BROKER-REF            PIC X(14).
           05  PAYF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYF-FILLER          PIC X(20).
