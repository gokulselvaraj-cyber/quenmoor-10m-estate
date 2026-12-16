      * ==================================================================
      * COPYBOOK : PAYB058G - EMEA1BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB058G.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(16).
           05  PAYB-PRIORITY              PIC S9(9) COMP.
           05  PAYB-REMARKS               PIC X(120).
           05  PAYB-CREATED-BY            PIC X(12).
           05  PAYB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYB-INSURED-NAME          PIC X(60).
           05  PAYB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYB-LINE-COUNT            PIC S9(9) COMP.
           05  PAYB-LIEN-FLAG             PIC X.
           05  PAYB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYB-FILLER          PIC X(32).
