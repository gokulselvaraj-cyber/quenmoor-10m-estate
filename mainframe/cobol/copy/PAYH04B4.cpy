      * ==================================================================
      * COPYBOOK : PAYH04B4 - BALTIC HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH04B4.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(12).
           05  PAYH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYH-TREATY-REF            PIC X(12).
           05  PAYH-LINE-COUNT            PIC S9(9) COMP.
           05  PAYH-INSURED-NAME          PIC X(60).
           05  PAYH-CURRENCY-CODE         PIC X(3).
           05  PAYH-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYH-VOYAGE-REF            PIC X(16).
           05  PAYH-REMARKS               PIC X(120).
           05  PAYH-SETTLEMENT-DATE       PIC 9(8).
           05  PAYH-SETTLEMENT-DATE-R REDEFINES PAYH-SETTLEMENT-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-VESSEL-NAME           PIC X(40).
           05  PAYH-BROKER-REF            PIC X(14).
           05  PAYH-FILLER          PIC X(32).
