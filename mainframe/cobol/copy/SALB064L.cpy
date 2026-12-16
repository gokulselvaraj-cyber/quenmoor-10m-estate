      * ==================================================================
      * COPYBOOK : SALB064L - AMER1BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB064L.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(16).
           05  SALB-APPROVED-FLAG         PIC X.
           05  SALB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALB-PRIORITY              PIC S9(9) COMP.
           05  SALB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALB-CREATED-TS            PIC X(26).
           05  SALB-EXPIRY-DATE           PIC 9(8).
           05  SALB-EXPIRY-DATE-R REDEFINES SALB-EXPIRY-DATE.
               10  SALB-YYYY  PIC 9(4).
               10  SALB-MM    PIC 99.
               10  SALB-DD    PIC 99.
           05  SALB-UPDATED-TS            PIC X(26).
           05  SALB-LIEN-FLAG             PIC X.
           05  SALB-QUANTITY              PIC S9(9) COMP.
           05  SALB-INSURED-NAME          PIC X(60).
           05  SALB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALB-PORT-OF-LOADING       PIC X(5).
           05  SALB-FILLER          PIC X(37).
