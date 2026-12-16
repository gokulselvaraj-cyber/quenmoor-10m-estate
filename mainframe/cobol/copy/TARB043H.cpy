      * ==================================================================
      * COPYBOOK : TARB043H - BALTIC BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB043H.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(12).
           05  TARB-CREATED-BY            PIC X(12).
           05  TARB-QUANTITY              PIC S9(9) COMP.
           05  TARB-PORT-OF-LOADING       PIC X(5).
           05  TARB-TREATY-REF            PIC X(12).
           05  TARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARB-CREATED-TS            PIC X(26).
           05  TARB-LIEN-FLAG             PIC X.
           05  TARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARB-FILLER          PIC X(21).
