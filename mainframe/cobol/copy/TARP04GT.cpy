      * ==================================================================
      * COPYBOOK : TARP04GT - LEVANT PROJECT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARP04GT.
           05  TARP-REC-TYPE        PIC X(2).
           05  TARP-TARIFF-NO             PIC X(12).
           05  TARP-PROJECT-REF           PIC X(12).
           05  TARP-PORT-OF-DISCHARGE     PIC X(5).
           05  TARP-CREATED-BY            PIC X(12).
           05  TARP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARP-INSURED-NAME          PIC X(60).
           05  TARP-VOYAGE-REF            PIC X(16).
           05  TARP-PRIORITY              PIC S9(9) COMP.
           05  TARP-QUANTITY              PIC S9(9) COMP.
           05  TARP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARP-FILLER          PIC X(21).
