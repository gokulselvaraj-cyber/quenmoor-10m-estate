      * ==================================================================
      * COPYBOOK : SALM02GX - NORDIC MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM02GX.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(16).
           05  SALM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALM-EFFECTIVE-DATE        PIC 9(8).
           05  SALM-EFFECTIVE-DATE-R REDEFINES SALM-EFFECTIVE-DATE.
               10  SALM-YYYY  PIC 9(4).
               10  SALM-MM    PIC 99.
               10  SALM-DD    PIC 99.
           05  SALM-CARGO-CLASS           PIC X(4).
           05  SALM-PORT-OF-DISCHARGE     PIC X(5).
           05  SALM-CREATED-BY            PIC X(12).
           05  SALM-PERIL-CODE            PIC X(4).
           05  SALM-CANCELLED-FLAG        PIC X.
           05  SALM-SETTLEMENT-DATE       PIC 9(8).
           05  SALM-SETTLEMENT-DATE-R REDEFINES SALM-SETTLEMENT-DATE.
               10  SALM-YYYY  PIC 9(4).
               10  SALM-MM    PIC 99.
               10  SALM-DD    PIC 99.
           05  SALM-EXPIRY-DATE           PIC 9(8).
           05  SALM-EXPIRY-DATE-R REDEFINES SALM-EXPIRY-DATE.
               10  SALM-YYYY  PIC 9(4).
               10  SALM-MM    PIC 99.
               10  SALM-DD    PIC 99.
           05  SALM-QUANTITY              PIC S9(9) COMP.
           05  SALM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALM-FILLER          PIC X(25).
