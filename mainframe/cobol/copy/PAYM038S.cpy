      * ==================================================================
      * COPYBOOK : PAYM038S - IBERIA MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM038S.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(10).
           05  PAYM-LIEN-FLAG             PIC X.
           05  PAYM-CREATED-TS            PIC X(26).
           05  PAYM-PRIORITY              PIC S9(9) COMP.
           05  PAYM-PERIL-CODE            PIC X(4).
           05  PAYM-QUANTITY              PIC S9(9) COMP.
           05  PAYM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYM-CREATED-BY            PIC X(12).
           05  PAYM-FILLER          PIC X(20).
