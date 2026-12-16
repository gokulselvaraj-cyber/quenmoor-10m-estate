      * ==================================================================
      * COPYBOOK : PAYB02GG - NORDIC BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB02GG.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(16).
           05  PAYB-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYB-PERIL-CODE            PIC X(4).
           05  PAYB-CREATED-BY            PIC X(12).
           05  PAYB-LINE-COUNT            PIC S9(9) COMP.
           05  PAYB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYB-COUNTRY-CODE          PIC X(2).
           05  PAYB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYB-FILLER          PIC X(32).
