      * ==================================================================
      * COPYBOOK : INVH07OR - IBERIA1HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH07OR.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(16).
           05  INVH-QUANTITY              PIC S9(9) COMP.
           05  INVH-VOYAGE-REF            PIC X(16).
           05  INVH-STATUS-CODE           PIC X(3).
           05  INVH-CURRENCY-CODE         PIC X(3).
           05  INVH-LIEN-FLAG             PIC X.
           05  INVH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVH-LINE-COUNT            PIC S9(9) COMP.
           05  INVH-INSURED-NAME          PIC X(60).
           05  INVH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVH-CONTACT-EMAIL         PIC X(80).
           05  INVH-PRIORITY              PIC S9(9) COMP.
           05  INVH-FILLER          PIC X(19).
