      * ==================================================================
      * COPYBOOK : PAYI062G - APAC1INLAND PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYI062G.
           05  PAYI-REC-TYPE        PIC X(2).
           05  PAYI-PAYMENT-NO            PIC X(12).
           05  PAYI-INLAND-REF            PIC X(12).
           05  PAYI-QUANTITY              PIC S9(9) COMP.
           05  PAYI-VOYAGE-REF            PIC X(16).
           05  PAYI-PRIORITY              PIC S9(9) COMP.
           05  PAYI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYI-INSURED-NAME          PIC X(60).
           05  PAYI-APPROVED-FLAG         PIC X.
           05  PAYI-FILLER          PIC X(32).
