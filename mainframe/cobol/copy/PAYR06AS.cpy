      * ==================================================================
      * COPYBOOK : PAYR06AS - AMER1REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR06AS.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(12).
           05  PAYR-SETTLEMENT-DATE       PIC 9(8).
           05  PAYR-SETTLEMENT-DATE-R REDEFINES PAYR-SETTLEMENT-DATE.
               10  PAYR-YYYY  PIC 9(4).
               10  PAYR-MM    PIC 99.
               10  PAYR-DD    PIC 99.
           05  PAYR-LINE-COUNT            PIC S9(9) COMP.
           05  PAYR-STATUS-CODE           PIC X(3).
           05  PAYR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYR-CARGO-CLASS           PIC X(4).
           05  PAYR-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYR-CONTACT-EMAIL         PIC X(80).
           05  PAYR-APPROVED-FLAG         PIC X.
           05  PAYR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYR-FILLER          PIC X(20).
