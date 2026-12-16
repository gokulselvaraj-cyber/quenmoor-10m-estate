      * ==================================================================
      * COPYBOOK : HOLO04GZ - LEVANT OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO04GZ.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(12).
           05  HOLO-CURRENCY-CODE         PIC X(3).
           05  HOLO-APPROVED-FLAG         PIC X.
           05  HOLO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLO-SETTLEMENT-DATE       PIC 9(8).
           05  HOLO-SETTLEMENT-DATE-R REDEFINES HOLO-SETTLEMENT-DATE.
               10  HOLO-YYYY  PIC 9(4).
               10  HOLO-MM    PIC 99.
               10  HOLO-DD    PIC 99.
           05  HOLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLO-CREATED-BY            PIC X(12).
           05  HOLO-COUNTRY-CODE          PIC X(2).
           05  HOLO-PERIL-CODE            PIC X(4).
           05  HOLO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLO-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLO-FILLER          PIC X(27).
