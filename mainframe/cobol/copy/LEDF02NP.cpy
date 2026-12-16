      * ==================================================================
      * COPYBOOK : LEDF02NP - NORDIC FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF02NP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(10).
           05  LEDF-EFFECTIVE-DATE        PIC 9(8).
           05  LEDF-EFFECTIVE-DATE-R REDEFINES LEDF-EFFECTIVE-DATE.
               10  LEDF-YYYY  PIC 9(4).
               10  LEDF-MM    PIC 99.
               10  LEDF-DD    PIC 99.
           05  LEDF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDF-SETTLEMENT-DATE       PIC 9(8).
           05  LEDF-SETTLEMENT-DATE-R REDEFINES LEDF-SETTLEMENT-DATE.
               10  LEDF-YYYY  PIC 9(4).
               10  LEDF-MM    PIC 99.
               10  LEDF-DD    PIC 99.
           05  LEDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDF-VESSEL-NAME           PIC X(40).
           05  LEDF-STATUS-CODE           PIC X(3).
           05  LEDF-INSURED-NAME          PIC X(60).
           05  LEDF-PORT-OF-LOADING       PIC X(5).
           05  LEDF-APPROVED-FLAG         PIC X.
           05  LEDF-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDF-FILLER          PIC X(29).
