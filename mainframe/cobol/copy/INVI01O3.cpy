      * ==================================================================
      * COPYBOOK : INVI01O3 - AMER INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI01O3.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(12).
           05  INVI-BROKER-REF            PIC X(14).
           05  INVI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVI-PERIL-CODE            PIC X(4).
           05  INVI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVI-CURRENCY-CODE         PIC X(3).
           05  INVI-CONTACT-EMAIL         PIC X(80).
           05  INVI-VESSEL-NAME           PIC X(40).
           05  INVI-LINE-COUNT            PIC S9(9) COMP.
           05  INVI-PORT-OF-LOADING       PIC X(5).
           05  INVI-LIEN-FLAG             PIC X.
           05  INVI-FILLER          PIC X(19).
