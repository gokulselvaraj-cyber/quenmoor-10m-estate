      * ==================================================================
      * COPYBOOK : PAYL01RG - AMER LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL01RG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(12).
           05  PAYL-PERIL-CODE            PIC X(4).
           05  PAYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-CONTACT-EMAIL         PIC X(80).
           05  PAYL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYL-LIEN-FLAG             PIC X.
           05  PAYL-LINE-COUNT            PIC S9(9) COMP.
           05  PAYL-STATUS-CODE           PIC X(3).
           05  PAYL-FILLER          PIC X(20).
