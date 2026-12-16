      * ==================================================================
      * COPYBOOK : PAYH04V4 - LEVANT HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH04V4.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(10).
           05  PAYH-UPDATED-TS            PIC X(26).
           05  PAYH-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYH-REMARKS               PIC X(120).
           05  PAYH-CONTACT-EMAIL         PIC X(80).
           05  PAYH-SURVEYOR-REF          PIC X(12).
           05  PAYH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYH-CANCELLED-FLAG        PIC X.
           05  PAYH-PRIORITY              PIC S9(9) COMP.
           05  PAYH-TREATY-REF            PIC X(12).
           05  PAYH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYH-LINE-COUNT            PIC S9(9) COMP.
           05  PAYH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYH-FILLER          PIC X(32).
