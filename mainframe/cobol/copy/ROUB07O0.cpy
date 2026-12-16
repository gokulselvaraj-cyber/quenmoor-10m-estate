      * ==================================================================
      * COPYBOOK : ROUB07O0 - IBERIA1BROKER ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUB07O0.
           05  ROUB-REC-TYPE        PIC X(2).
           05  ROUB-ROUTE-NO              PIC X(12).
           05  ROUB-BROKER-REF            PIC X(16).
           05  ROUB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUB-SETTLEMENT-DATE       PIC 9(8).
           05  ROUB-SETTLEMENT-DATE-R REDEFINES ROUB-SETTLEMENT-DATE.
               10  ROUB-YYYY  PIC 9(4).
               10  ROUB-MM    PIC 99.
               10  ROUB-DD    PIC 99.
           05  ROUB-CREATED-BY            PIC X(12).
           05  ROUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUB-LIEN-FLAG             PIC X.
           05  ROUB-INSURED-NAME          PIC X(60).
           05  ROUB-COUNTRY-CODE          PIC X(2).
           05  ROUB-LINE-COUNT            PIC S9(9) COMP.
           05  ROUB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUB-PERIL-CODE            PIC X(4).
           05  ROUB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUB-TREATY-REF            PIC X(12).
           05  ROUB-FILLER          PIC X(16).
