      * ==================================================================
      * COPYBOOK : PAYB07GG - IBERIA1BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB07GG.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(10).
           05  PAYB-SURVEYOR-REF          PIC X(12).
           05  PAYB-CREATED-BY            PIC X(12).
           05  PAYB-INSURED-NAME          PIC X(60).
           05  PAYB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYB-PRIORITY              PIC S9(9) COMP.
           05  PAYB-COUNTRY-CODE          PIC X(2).
           05  PAYB-REMARKS               PIC X(120).
           05  PAYB-CURRENCY-CODE         PIC X(3).
           05  PAYB-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYB-APPROVED-FLAG         PIC X.
           05  PAYB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYB-FILLER          PIC X(32).
