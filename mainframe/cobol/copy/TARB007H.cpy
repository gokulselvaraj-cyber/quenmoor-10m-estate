      * ==================================================================
      * COPYBOOK : TARB007H - BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB007H.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(10).
           05  TARB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARB-QUANTITY              PIC S9(9) COMP.
           05  TARB-CONTACT-EMAIL         PIC X(80).
           05  TARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARB-PORT-OF-DISCHARGE     PIC X(5).
           05  TARB-CREATED-TS            PIC X(26).
           05  TARB-CARGO-CLASS           PIC X(4).
           05  TARB-PRIORITY              PIC S9(9) COMP.
           05  TARB-FILLER          PIC X(21).
