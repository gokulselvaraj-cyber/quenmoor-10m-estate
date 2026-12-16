      * ==================================================================
      * COPYBOOK : ACCI06XM - NORDIC1INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI06XM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(16).
           05  ACCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCI-INSURED-NAME          PIC X(60).
           05  ACCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCI-CREATED-TS            PIC X(26).
           05  ACCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCI-EXPIRY-DATE           PIC 9(8).
           05  ACCI-EXPIRY-DATE-R REDEFINES ACCI-EXPIRY-DATE.
               10  ACCI-YYYY  PIC 9(4).
               10  ACCI-MM    PIC 99.
               10  ACCI-DD    PIC 99.
           05  ACCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCI-PERIL-CODE            PIC X(4).
           05  ACCI-FILLER          PIC X(26).
