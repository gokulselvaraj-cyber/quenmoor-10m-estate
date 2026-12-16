      * ==================================================================
      * COPYBOOK : INVB0463 - BALTIC BROKER INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVB0463.
           05  INVB-REC-TYPE        PIC X(2).
           05  INVB-INVOICE-NO            PIC X(12).
           05  INVB-BROKER-REF            PIC X(16).
           05  INVB-SURVEYOR-REF          PIC X(12).
           05  INVB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVB-CANCELLED-FLAG        PIC X.
           05  INVB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVB-INSURED-NAME          PIC X(60).
           05  INVB-FILLER          PIC X(19).
