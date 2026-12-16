      * ==================================================================
      * COPYBOOK : INVL0053 - LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL0053.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(16).
           05  INVL-VOYAGE-REF            PIC X(16).
           05  INVL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVL-CONTACT-EMAIL         PIC X(80).
           05  INVL-PORT-OF-DISCHARGE     PIC X(5).
           05  INVL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVL-CANCELLED-FLAG        PIC X.
           05  INVL-FILLER          PIC X(31).
