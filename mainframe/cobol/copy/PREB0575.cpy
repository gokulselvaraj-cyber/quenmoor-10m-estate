      * ==================================================================
      * COPYBOOK : PREB0575 - EMEA1BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB0575.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(16).
           05  PREB-CANCELLED-FLAG        PIC X.
           05  PREB-CREATED-BY            PIC X(12).
           05  PREB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREB-REMARKS               PIC X(120).
           05  PREB-TREATY-REF            PIC X(12).
           05  PREB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREB-FILLER          PIC X(33).
