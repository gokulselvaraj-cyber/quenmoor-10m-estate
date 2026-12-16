      * ==================================================================
      * COPYBOOK : SALO07BX - IBERIA1OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO07BX.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(10).
           05  SALO-BROKER-REF            PIC X(14).
           05  SALO-PORT-OF-LOADING       PIC X(5).
           05  SALO-SETTLEMENT-DATE       PIC 9(8).
           05  SALO-SETTLEMENT-DATE-R REDEFINES SALO-SETTLEMENT-DATE.
               10  SALO-YYYY  PIC 9(4).
               10  SALO-MM    PIC 99.
               10  SALO-DD    PIC 99.
           05  SALO-PRIORITY              PIC S9(9) COMP.
           05  SALO-CREATED-TS            PIC X(26).
           05  SALO-UPDATED-TS            PIC X(26).
           05  SALO-QUANTITY              PIC S9(9) COMP.
           05  SALO-LIEN-FLAG             PIC X.
           05  SALO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALO-EFFECTIVE-DATE        PIC 9(8).
           05  SALO-EFFECTIVE-DATE-R REDEFINES SALO-EFFECTIVE-DATE.
               10  SALO-YYYY  PIC 9(4).
               10  SALO-MM    PIC 99.
               10  SALO-DD    PIC 99.
           05  SALO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALO-FILLER          PIC X(37).
