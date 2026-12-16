      * ==================================================================
      * COPYBOOK : ENDF058H - EMEA1FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF058H.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(12).
           05  ENDF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDF-PERIL-CODE            PIC X(4).
           05  ENDF-QUANTITY              PIC S9(9) COMP.
           05  ENDF-PORT-OF-LOADING       PIC X(5).
           05  ENDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDF-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDF-CREATED-BY            PIC X(12).
           05  ENDF-FILLER          PIC X(33).
