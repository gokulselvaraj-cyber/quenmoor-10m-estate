      * ==================================================================
      * COPYBOOK : PAYB06CG - AMER1BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB06CG.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(10).
           05  PAYB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYB-CONTACT-EMAIL         PIC X(80).
           05  PAYB-PORT-OF-LOADING       PIC X(5).
           05  PAYB-SETTLEMENT-DATE       PIC 9(8).
           05  PAYB-SETTLEMENT-DATE-R REDEFINES PAYB-SETTLEMENT-DATE.
               10  PAYB-YYYY  PIC 9(4).
               10  PAYB-MM    PIC 99.
               10  PAYB-DD    PIC 99.
           05  PAYB-SURVEYOR-REF          PIC X(12).
           05  PAYB-VESSEL-NAME           PIC X(40).
           05  PAYB-LINE-COUNT            PIC S9(9) COMP.
           05  PAYB-CREATED-TS            PIC X(26).
           05  PAYB-EFFECTIVE-DATE        PIC 9(8).
           05  PAYB-EFFECTIVE-DATE-R REDEFINES PAYB-EFFECTIVE-DATE.
               10  PAYB-YYYY  PIC 9(4).
               10  PAYB-MM    PIC 99.
               10  PAYB-DD    PIC 99.
           05  PAYB-CARGO-CLASS           PIC X(4).
           05  PAYB-FILLER          PIC X(32).
