      * ==================================================================
      * COPYBOOK : LEDF023P - AMER FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF023P.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(10).
           05  LEDF-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDF-CREATED-BY            PIC X(12).
           05  LEDF-REMARKS               PIC X(120).
           05  LEDF-PRIORITY              PIC S9(9) COMP.
           05  LEDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDF-BROKER-REF            PIC X(14).
           05  LEDF-COUNTRY-CODE          PIC X(2).
           05  LEDF-PORT-OF-LOADING       PIC X(5).
           05  LEDF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDF-PERIL-CODE            PIC X(4).
           05  LEDF-FILLER          PIC X(29).
