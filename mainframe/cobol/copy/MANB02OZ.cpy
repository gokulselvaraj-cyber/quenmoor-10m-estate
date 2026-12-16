      * ==================================================================
      * COPYBOOK : MANB02OZ - NORDIC BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB02OZ.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(12).
           05  MANB-CREATED-BY            PIC X(12).
           05  MANB-LINE-COUNT            PIC S9(9) COMP.
           05  MANB-CONTACT-EMAIL         PIC X(80).
           05  MANB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANB-PORT-OF-DISCHARGE     PIC X(5).
           05  MANB-INSURED-NAME          PIC X(60).
           05  MANB-UPDATED-TS            PIC X(26).
           05  MANB-QUANTITY              PIC S9(9) COMP.
           05  MANB-CARGO-CLASS           PIC X(4).
           05  MANB-PERIL-CODE            PIC X(4).
           05  MANB-FILLER          PIC X(27).
