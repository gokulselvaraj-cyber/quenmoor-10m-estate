      * ==================================================================
      * COPYBOOK : TARB00RH - EMEA BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB00RH.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(12).
           05  TARB-VESSEL-NAME           PIC X(40).
           05  TARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARB-QUANTITY              PIC S9(9) COMP.
           05  TARB-LIEN-FLAG             PIC X.
           05  TARB-CARGO-CLASS           PIC X(4).
           05  TARB-FILLER          PIC X(21).
