      * ==================================================================
      * COPYBOOK : PAYR01AS - APAC REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR01AS.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(10).
           05  PAYR-LINE-COUNT            PIC S9(9) COMP.
           05  PAYR-CONTACT-EMAIL         PIC X(80).
           05  PAYR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYR-VOYAGE-REF            PIC X(16).
           05  PAYR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYR-PRIORITY              PIC S9(9) COMP.
           05  PAYR-PORT-OF-LOADING       PIC X(5).
           05  PAYR-STATUS-CODE           PIC X(3).
           05  PAYR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYR-REMARKS               PIC X(120).
           05  PAYR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYR-FILLER          PIC X(20).
