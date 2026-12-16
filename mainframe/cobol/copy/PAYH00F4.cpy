      * ==================================================================
      * COPYBOOK : PAYH00F4 - HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH00F4.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(16).
           05  PAYH-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYH-LINE-COUNT            PIC S9(9) COMP.
           05  PAYH-LIEN-FLAG             PIC X.
           05  PAYH-VESSEL-NAME           PIC X(40).
           05  PAYH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYH-PORT-OF-LOADING       PIC X(5).
           05  PAYH-FILLER          PIC X(32).
