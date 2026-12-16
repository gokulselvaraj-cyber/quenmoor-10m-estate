      * ==================================================================
      * COPYBOOK : INVL03H3 - GULF LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL03H3.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(16).
           05  INVL-PRIORITY              PIC S9(9) COMP.
           05  INVL-LIEN-FLAG             PIC X.
           05  INVL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVL-CARGO-CLASS           PIC X(4).
           05  INVL-PORT-OF-DISCHARGE     PIC X(5).
           05  INVL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVL-FILLER          PIC X(31).
