      * ==================================================================
      * COPYBOOK : PAYI03AG - IBERIA INLAND PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYI03AG.
           05  PAYI-REC-TYPE        PIC X(2).
           05  PAYI-PAYMENT-NO            PIC X(12).
           05  PAYI-INLAND-REF            PIC X(12).
           05  PAYI-LINE-COUNT            PIC S9(9) COMP.
           05  PAYI-CANCELLED-FLAG        PIC X.
           05  PAYI-PERIL-CODE            PIC X(4).
           05  PAYI-INSURED-NAME          PIC X(60).
           05  PAYI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYI-COUNTRY-CODE          PIC X(2).
           05  PAYI-CREATED-BY            PIC X(12).
           05  PAYI-FILLER          PIC X(32).
