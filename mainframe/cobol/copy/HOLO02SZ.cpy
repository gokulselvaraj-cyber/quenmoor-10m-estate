      * ==================================================================
      * COPYBOOK : HOLO02SZ - IBERIA OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO02SZ.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(10).
           05  HOLO-CREATED-BY            PIC X(12).
           05  HOLO-CARGO-CLASS           PIC X(4).
           05  HOLO-EXPIRY-DATE           PIC 9(8).
           05  HOLO-EXPIRY-DATE-R REDEFINES HOLO-EXPIRY-DATE.
               10  HOLO-YYYY  PIC 9(4).
               10  HOLO-MM    PIC 99.
               10  HOLO-DD    PIC 99.
           05  HOLO-CREATED-TS            PIC X(26).
           05  HOLO-VOYAGE-REF            PIC X(16).
           05  HOLO-PRIORITY              PIC S9(9) COMP.
           05  HOLO-PORT-OF-LOADING       PIC X(5).
           05  HOLO-STATUS-CODE           PIC X(3).
           05  HOLO-APPROVED-FLAG         PIC X.
           05  HOLO-FILLER          PIC X(27).
