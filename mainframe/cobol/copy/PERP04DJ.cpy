      * ==================================================================
      * COPYBOOK : PERP04DJ - BALTIC PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP04DJ.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(12).
           05  PERP-UPDATED-TS            PIC X(26).
           05  PERP-EXPIRY-DATE           PIC 9(8).
           05  PERP-EXPIRY-DATE-R REDEFINES PERP-EXPIRY-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-STATUS-CODE           PIC X(3).
           05  PERP-CARGO-CLASS           PIC X(4).
           05  PERP-CREATED-TS            PIC X(26).
           05  PERP-PORT-OF-DISCHARGE     PIC X(5).
           05  PERP-VESSEL-NAME           PIC X(40).
           05  PERP-PERIL-CODE            PIC X(4).
           05  PERP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERP-QUANTITY              PIC S9(9) COMP.
           05  PERP-FILLER          PIC X(23).
