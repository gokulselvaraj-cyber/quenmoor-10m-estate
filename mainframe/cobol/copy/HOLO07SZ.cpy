      * ==================================================================
      * COPYBOOK : HOLO07SZ - GULF1OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO07SZ.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(12).
           05  HOLO-PERIL-CODE            PIC X(4).
           05  HOLO-CANCELLED-FLAG        PIC X.
           05  HOLO-TREATY-REF            PIC X(12).
           05  HOLO-UPDATED-TS            PIC X(26).
           05  HOLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLO-CURRENCY-CODE         PIC X(3).
           05  HOLO-EFFECTIVE-DATE        PIC 9(8).
           05  HOLO-EFFECTIVE-DATE-R REDEFINES HOLO-EFFECTIVE-DATE.
               10  HOLO-YYYY  PIC 9(4).
               10  HOLO-MM    PIC 99.
               10  HOLO-DD    PIC 99.
           05  HOLO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLO-LINE-COUNT            PIC S9(9) COMP.
           05  HOLO-SURVEYOR-REF          PIC X(12).
           05  HOLO-LIEN-FLAG             PIC X.
           05  HOLO-REMARKS               PIC X(120).
           05  HOLO-FILLER          PIC X(27).
