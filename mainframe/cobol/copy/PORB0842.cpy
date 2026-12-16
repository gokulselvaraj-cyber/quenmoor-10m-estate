      * ==================================================================
      * COPYBOOK : PORB0842 - GULF1BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB0842.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(10).
           05  PORB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORB-QUANTITY              PIC S9(9) COMP.
           05  PORB-REMARKS               PIC X(120).
           05  PORB-CARGO-CLASS           PIC X(4).
           05  PORB-UPDATED-TS            PIC X(26).
           05  PORB-CONTACT-EMAIL         PIC X(80).
           05  PORB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORB-CURRENCY-CODE         PIC X(3).
           05  PORB-FILLER          PIC X(18).
