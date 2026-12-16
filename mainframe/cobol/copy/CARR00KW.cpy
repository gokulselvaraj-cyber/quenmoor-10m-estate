      * ==================================================================
      * COPYBOOK : CARR00KW - EMEA REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR00KW.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(10).
           05  CARR-APPROVED-FLAG         PIC X.
           05  CARR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARR-CURRENCY-CODE         PIC X(3).
           05  CARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARR-CONTACT-EMAIL         PIC X(80).
           05  CARR-STATUS-CODE           PIC X(3).
           05  CARR-VOYAGE-REF            PIC X(16).
           05  CARR-LINE-COUNT            PIC S9(9) COMP.
           05  CARR-FILLER          PIC X(24).
