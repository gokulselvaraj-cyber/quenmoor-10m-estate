      * ==================================================================
      * COPYBOOK : PAYL053G - EMEA1LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL053G.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(12).
           05  PAYL-VESSEL-NAME           PIC X(40).
           05  PAYL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYL-SURVEYOR-REF          PIC X(12).
           05  PAYL-CURRENCY-CODE         PIC X(3).
           05  PAYL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYL-COUNTRY-CODE          PIC X(2).
           05  PAYL-PRIORITY              PIC S9(9) COMP.
           05  PAYL-FILLER          PIC X(20).
