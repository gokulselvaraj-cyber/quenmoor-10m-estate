      * ==================================================================
      * COPYBOOK : RATP02UG - IBERIA PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP02UG.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(12).
           05  RATP-CREATED-TS            PIC X(26).
           05  RATP-CARGO-CLASS           PIC X(4).
           05  RATP-INSURED-NAME          PIC X(60).
           05  RATP-CURRENCY-CODE         PIC X(3).
           05  RATP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATP-CONTACT-EMAIL         PIC X(80).
           05  RATP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATP-LIEN-FLAG             PIC X.
           05  RATP-PRIORITY              PIC S9(9) COMP.
           05  RATP-FILLER          PIC X(32).
