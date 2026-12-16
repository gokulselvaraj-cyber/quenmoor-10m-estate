      * ==================================================================
      * COPYBOOK : SALH03J9 - GULF HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH03J9.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(12).
           05  SALH-PORT-OF-DISCHARGE     PIC X(5).
           05  SALH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALH-SETTLEMENT-DATE       PIC 9(8).
           05  SALH-SETTLEMENT-DATE-R REDEFINES SALH-SETTLEMENT-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-PERIL-CODE            PIC X(4).
           05  SALH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALH-QUANTITY              PIC S9(9) COMP.
           05  SALH-EXPIRY-DATE           PIC 9(8).
           05  SALH-EXPIRY-DATE-R REDEFINES SALH-EXPIRY-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALH-REMARKS               PIC X(120).
           05  SALH-FILLER          PIC X(37).
