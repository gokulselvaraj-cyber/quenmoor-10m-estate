      * ==================================================================
      * COPYBOOK : PAYR01US - AMER REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR01US.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(10).
           05  PAYR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYR-STATUS-CODE           PIC X(3).
           05  PAYR-VOYAGE-REF            PIC X(16).
           05  PAYR-CARGO-CLASS           PIC X(4).
           05  PAYR-SURVEYOR-REF          PIC X(12).
           05  PAYR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYR-QUANTITY              PIC S9(9) COMP.
           05  PAYR-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYR-LIEN-FLAG             PIC X.
           05  PAYR-FILLER          PIC X(20).
