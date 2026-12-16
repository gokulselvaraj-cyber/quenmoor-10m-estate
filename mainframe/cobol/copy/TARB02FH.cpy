      * ==================================================================
      * COPYBOOK : TARB02FH - NORDIC BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB02FH.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(12).
           05  TARB-LINE-COUNT            PIC S9(9) COMP.
           05  TARB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARB-TREATY-REF            PIC X(12).
           05  TARB-PORT-OF-DISCHARGE     PIC X(5).
           05  TARB-VOYAGE-REF            PIC X(16).
           05  TARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARB-STATUS-CODE           PIC X(3).
           05  TARB-LIEN-FLAG             PIC X.
           05  TARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARB-FILLER          PIC X(21).
