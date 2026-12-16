      * ==================================================================
      * COPYBOOK : QUOH03AE - IBERIA HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH03AE.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(12).
           05  QUOH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOH-PORT-OF-LOADING       PIC X(5).
           05  QUOH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOH-LIEN-FLAG             PIC X.
           05  QUOH-CONTACT-EMAIL         PIC X(80).
           05  QUOH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOH-LINE-COUNT            PIC S9(9) COMP.
           05  QUOH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOH-CREATED-BY            PIC X(12).
           05  QUOH-FILLER          PIC X(30).
