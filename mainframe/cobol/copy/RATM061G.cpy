      * ==================================================================
      * COPYBOOK : RATM061G - APAC1MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM061G.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(16).
           05  RATM-COUNTRY-CODE          PIC X(2).
           05  RATM-CURRENCY-CODE         PIC X(3).
           05  RATM-CREATED-BY            PIC X(12).
           05  RATM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATM-LIEN-FLAG             PIC X.
           05  RATM-PORT-OF-LOADING       PIC X(5).
           05  RATM-PRIORITY              PIC S9(9) COMP.
           05  RATM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-FILLER          PIC X(20).
