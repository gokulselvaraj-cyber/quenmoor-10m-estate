      * ==================================================================
      * COPYBOOK : ACCB07RM - IBERIA1BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB07RM.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(12).
           05  ACCB-SETTLEMENT-DATE       PIC 9(8).
           05  ACCB-SETTLEMENT-DATE-R REDEFINES ACCB-SETTLEMENT-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-VOYAGE-REF            PIC X(16).
           05  ACCB-LIEN-FLAG             PIC X.
           05  ACCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCB-PORT-OF-LOADING       PIC X(5).
           05  ACCB-CURRENCY-CODE         PIC X(3).
           05  ACCB-INSURED-NAME          PIC X(60).
           05  ACCB-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCB-VESSEL-NAME           PIC X(40).
           05  ACCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCB-PRIORITY              PIC S9(9) COMP.
           05  ACCB-PERIL-CODE            PIC X(4).
           05  ACCB-FILLER          PIC X(26).
