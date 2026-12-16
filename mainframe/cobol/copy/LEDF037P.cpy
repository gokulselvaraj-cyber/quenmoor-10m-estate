      * ==================================================================
      * COPYBOOK : LEDF037P - IBERIA FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF037P.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(12).
           05  LEDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDF-CREATED-BY            PIC X(12).
           05  LEDF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDF-CANCELLED-FLAG        PIC X.
           05  LEDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDF-PORT-OF-LOADING       PIC X(5).
           05  LEDF-PRIORITY              PIC S9(9) COMP.
           05  LEDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDF-SETTLEMENT-DATE       PIC 9(8).
           05  LEDF-SETTLEMENT-DATE-R REDEFINES LEDF-SETTLEMENT-DATE.
               10  LEDF-YYYY  PIC 9(4).
               10  LEDF-MM    PIC 99.
               10  LEDF-DD    PIC 99.
           05  LEDF-FILLER          PIC X(29).
