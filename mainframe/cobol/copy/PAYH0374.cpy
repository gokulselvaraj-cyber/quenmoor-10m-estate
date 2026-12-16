      * ==================================================================
      * COPYBOOK : PAYH0374 - IBERIA HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH0374.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(10).
           05  PAYH-INSURED-NAME          PIC X(60).
           05  PAYH-CURRENCY-CODE         PIC X(3).
           05  PAYH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYH-CONTACT-EMAIL         PIC X(80).
           05  PAYH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYH-VESSEL-NAME           PIC X(40).
           05  PAYH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYH-SETTLEMENT-DATE       PIC 9(8).
           05  PAYH-SETTLEMENT-DATE-R REDEFINES PAYH-SETTLEMENT-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-LIEN-FLAG             PIC X.
           05  PAYH-LINE-COUNT            PIC S9(9) COMP.
           05  PAYH-FILLER          PIC X(32).
