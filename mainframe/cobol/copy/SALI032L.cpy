      * ==================================================================
      * COPYBOOK : SALI032L - IBERIA INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI032L.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(12).
           05  SALI-CREATED-TS            PIC X(26).
           05  SALI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALI-EXPIRY-DATE           PIC 9(8).
           05  SALI-EXPIRY-DATE-R REDEFINES SALI-EXPIRY-DATE.
               10  SALI-YYYY  PIC 9(4).
               10  SALI-MM    PIC 99.
               10  SALI-DD    PIC 99.
           05  SALI-STATUS-CODE           PIC X(3).
           05  SALI-CURRENCY-CODE         PIC X(3).
           05  SALI-EFFECTIVE-DATE        PIC 9(8).
           05  SALI-EFFECTIVE-DATE-R REDEFINES SALI-EFFECTIVE-DATE.
               10  SALI-YYYY  PIC 9(4).
               10  SALI-MM    PIC 99.
               10  SALI-DD    PIC 99.
           05  SALI-PORT-OF-LOADING       PIC X(5).
           05  SALI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALI-UPDATED-TS            PIC X(26).
           05  SALI-CARGO-CLASS           PIC X(4).
           05  SALI-SETTLEMENT-DATE       PIC 9(8).
           05  SALI-SETTLEMENT-DATE-R REDEFINES SALI-SETTLEMENT-DATE.
               10  SALI-YYYY  PIC 9(4).
               10  SALI-MM    PIC 99.
               10  SALI-DD    PIC 99.
           05  SALI-FILLER          PIC X(37).
