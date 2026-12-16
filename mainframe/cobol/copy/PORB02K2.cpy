      * ==================================================================
      * COPYBOOK : PORB02K2 - NORDIC BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB02K2.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(12).
           05  PORB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORB-LIEN-FLAG             PIC X.
           05  PORB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-INSURED-NAME          PIC X(60).
           05  PORB-PERIL-CODE            PIC X(4).
           05  PORB-CONTACT-EMAIL         PIC X(80).
           05  PORB-REMARKS               PIC X(120).
           05  PORB-STATUS-CODE           PIC X(3).
           05  PORB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORB-FILLER          PIC X(18).
