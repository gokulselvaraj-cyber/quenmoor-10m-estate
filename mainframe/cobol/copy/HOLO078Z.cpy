      * ==================================================================
      * COPYBOOK : HOLO078Z - IBERIA1OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO078Z.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(16).
           05  HOLO-STATUS-CODE           PIC X(3).
           05  HOLO-TREATY-REF            PIC X(12).
           05  HOLO-REMARKS               PIC X(120).
           05  HOLO-PORT-OF-LOADING       PIC X(5).
           05  HOLO-INSURED-NAME          PIC X(60).
           05  HOLO-CARGO-CLASS           PIC X(4).
           05  HOLO-COUNTRY-CODE          PIC X(2).
           05  HOLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLO-FILLER          PIC X(27).
