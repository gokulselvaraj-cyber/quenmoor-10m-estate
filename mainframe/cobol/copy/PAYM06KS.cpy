      * ==================================================================
      * COPYBOOK : PAYM06KS - AMER1MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM06KS.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(10).
           05  PAYM-LIEN-FLAG             PIC X.
           05  PAYM-CANCELLED-FLAG        PIC X.
           05  PAYM-BROKER-REF            PIC X(14).
           05  PAYM-PRIORITY              PIC S9(9) COMP.
           05  PAYM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYM-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYM-PERIL-CODE            PIC X(4).
           05  PAYM-QUANTITY              PIC S9(9) COMP.
           05  PAYM-CREATED-BY            PIC X(12).
           05  PAYM-FILLER          PIC X(20).
