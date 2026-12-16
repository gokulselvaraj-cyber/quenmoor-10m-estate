      * ==================================================================
      * COPYBOOK : HOLO03CZ - GULF OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO03CZ.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(10).
           05  HOLO-QUANTITY              PIC S9(9) COMP.
           05  HOLO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLO-CURRENCY-CODE         PIC X(3).
           05  HOLO-COUNTRY-CODE          PIC X(2).
           05  HOLO-BROKER-REF            PIC X(14).
           05  HOLO-PRIORITY              PIC S9(9) COMP.
           05  HOLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLO-FILLER          PIC X(27).
