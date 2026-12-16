      * ==================================================================
      * COPYBOOK : PORB05C2 - EMEA1BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB05C2.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(10).
           05  PORB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORB-CARGO-CLASS           PIC X(4).
           05  PORB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-SURVEYOR-REF          PIC X(12).
           05  PORB-PRIORITY              PIC S9(9) COMP.
           05  PORB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORB-LINE-COUNT            PIC S9(9) COMP.
           05  PORB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORB-CANCELLED-FLAG        PIC X.
           05  PORB-CREATED-BY            PIC X(12).
           05  PORB-REMARKS               PIC X(120).
           05  PORB-FILLER          PIC X(18).
