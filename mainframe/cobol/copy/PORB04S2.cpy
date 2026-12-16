      * ==================================================================
      * COPYBOOK : PORB04S2 - LEVANT BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB04S2.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(10).
           05  PORB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-LIEN-FLAG             PIC X.
           05  PORB-QUANTITY              PIC S9(9) COMP.
           05  PORB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORB-PRIORITY              PIC S9(9) COMP.
           05  PORB-CREATED-TS            PIC X(26).
           05  PORB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORB-FILLER          PIC X(18).
