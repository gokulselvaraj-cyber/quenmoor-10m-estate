      * ==================================================================
      * COPYBOOK : HOLO000Z - OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO000Z.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(10).
           05  HOLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLO-COUNTRY-CODE          PIC X(2).
           05  HOLO-LINE-COUNT            PIC S9(9) COMP.
           05  HOLO-VESSEL-NAME           PIC X(40).
           05  HOLO-VOYAGE-REF            PIC X(16).
           05  HOLO-PORT-OF-LOADING       PIC X(5).
           05  HOLO-CREATED-TS            PIC X(26).
           05  HOLO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLO-SETTLEMENT-DATE       PIC 9(8).
           05  HOLO-SETTLEMENT-DATE-R REDEFINES HOLO-SETTLEMENT-DATE.
               10  HOLO-YYYY  PIC 9(4).
               10  HOLO-MM    PIC 99.
               10  HOLO-DD    PIC 99.
           05  HOLO-FILLER          PIC X(27).
