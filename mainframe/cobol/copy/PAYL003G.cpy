      * ==================================================================
      * COPYBOOK : PAYL003G - LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL003G.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(10).
           05  PAYL-TREATY-REF            PIC X(12).
           05  PAYL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYL-VOYAGE-REF            PIC X(16).
           05  PAYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYL-CURRENCY-CODE         PIC X(3).
           05  PAYL-SURVEYOR-REF          PIC X(12).
           05  PAYL-LIEN-FLAG             PIC X.
           05  PAYL-PERIL-CODE            PIC X(4).
           05  PAYL-APPROVED-FLAG         PIC X.
           05  PAYL-FILLER          PIC X(20).
