      * ==================================================================
      * COPYBOOK : PAYS0504 - EMEA1STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS0504.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(16).
           05  PAYS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYS-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYS-LINE-COUNT            PIC S9(9) COMP.
           05  PAYS-CURRENCY-CODE         PIC X(3).
           05  PAYS-INSURED-NAME          PIC X(60).
           05  PAYS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-FILLER          PIC X(20).
