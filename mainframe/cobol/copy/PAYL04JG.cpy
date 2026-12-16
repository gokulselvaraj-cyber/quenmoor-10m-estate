      * ==================================================================
      * COPYBOOK : PAYL04JG - LEVANT LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL04JG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(10).
           05  PAYL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-SURVEYOR-REF          PIC X(12).
           05  PAYL-PRIORITY              PIC S9(9) COMP.
           05  PAYL-INSURED-NAME          PIC X(60).
           05  PAYL-CREATED-BY            PIC X(12).
           05  PAYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-FILLER          PIC X(20).
