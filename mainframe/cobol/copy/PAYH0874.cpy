      * ==================================================================
      * COPYBOOK : PAYH0874 - GULF1HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH0874.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(12).
           05  PAYH-STATUS-CODE           PIC X(3).
           05  PAYH-CARGO-CLASS           PIC X(4).
           05  PAYH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYH-SETTLEMENT-DATE       PIC 9(8).
           05  PAYH-SETTLEMENT-DATE-R REDEFINES PAYH-SETTLEMENT-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-TREATY-REF            PIC X(12).
           05  PAYH-CONTACT-EMAIL         PIC X(80).
           05  PAYH-REMARKS               PIC X(120).
           05  PAYH-FILLER          PIC X(32).
