      * ==================================================================
      * COPYBOOK : HOLO028Z - NORDIC OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO028Z.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(10).
           05  HOLO-CURRENCY-CODE         PIC X(3).
           05  HOLO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLO-STATUS-CODE           PIC X(3).
           05  HOLO-VESSEL-NAME           PIC X(40).
           05  HOLO-CREATED-TS            PIC X(26).
           05  HOLO-COUNTRY-CODE          PIC X(2).
           05  HOLO-CREATED-BY            PIC X(12).
           05  HOLO-EFFECTIVE-DATE        PIC 9(8).
           05  HOLO-EFFECTIVE-DATE-R REDEFINES HOLO-EFFECTIVE-DATE.
               10  HOLO-YYYY  PIC 9(4).
               10  HOLO-MM    PIC 99.
               10  HOLO-DD    PIC 99.
           05  HOLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLO-LINE-COUNT            PIC S9(9) COMP.
           05  HOLO-FILLER          PIC X(27).
