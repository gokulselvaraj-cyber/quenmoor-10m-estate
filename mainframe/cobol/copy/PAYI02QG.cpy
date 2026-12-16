      * ==================================================================
      * COPYBOOK : PAYI02QG - NORDIC INLAND PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYI02QG.
           05  PAYI-REC-TYPE        PIC X(2).
           05  PAYI-PAYMENT-NO            PIC X(12).
           05  PAYI-INLAND-REF            PIC X(16).
           05  PAYI-CURRENCY-CODE         PIC X(3).
           05  PAYI-COUNTRY-CODE          PIC X(2).
           05  PAYI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYI-QUANTITY              PIC S9(9) COMP.
           05  PAYI-CONTACT-EMAIL         PIC X(80).
           05  PAYI-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYI-APPROVED-FLAG         PIC X.
           05  PAYI-FILLER          PIC X(32).
