      * ==================================================================
      * COPYBOOK : INVL07X3 - GULF1LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL07X3.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(12).
           05  INVL-PORT-OF-DISCHARGE     PIC X(5).
           05  INVL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVL-QUANTITY              PIC S9(9) COMP.
           05  INVL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVL-LIEN-FLAG             PIC X.
           05  INVL-BROKER-REF            PIC X(14).
           05  INVL-PRIORITY              PIC S9(9) COMP.
           05  INVL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVL-PERIL-CODE            PIC X(4).
           05  INVL-FILLER          PIC X(31).
