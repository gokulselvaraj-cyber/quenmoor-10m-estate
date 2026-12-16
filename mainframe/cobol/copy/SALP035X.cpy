      * ==================================================================
      * COPYBOOK : SALP035X - IBERIA PROJECT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALP035X.
           05  SALP-REC-TYPE        PIC X(2).
           05  SALP-SALVAGE-NO            PIC X(12).
           05  SALP-PROJECT-REF           PIC X(12).
           05  SALP-PERIL-CODE            PIC X(4).
           05  SALP-INSURED-NAME          PIC X(60).
           05  SALP-QUANTITY              PIC S9(9) COMP.
           05  SALP-LIEN-FLAG             PIC X.
           05  SALP-EXPIRY-DATE           PIC 9(8).
           05  SALP-EXPIRY-DATE-R REDEFINES SALP-EXPIRY-DATE.
               10  SALP-YYYY  PIC 9(4).
               10  SALP-MM    PIC 99.
               10  SALP-DD    PIC 99.
           05  SALP-UPDATED-TS            PIC X(26).
           05  SALP-BROKER-REF            PIC X(14).
           05  SALP-VOYAGE-REF            PIC X(16).
           05  SALP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALP-SETTLEMENT-DATE       PIC 9(8).
           05  SALP-SETTLEMENT-DATE-R REDEFINES SALP-SETTLEMENT-DATE.
               10  SALP-YYYY  PIC 9(4).
               10  SALP-MM    PIC 99.
               10  SALP-DD    PIC 99.
           05  SALP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALP-FILLER          PIC X(37).
