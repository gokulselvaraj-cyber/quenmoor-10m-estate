      * ==================================================================
      * COPYBOOK : MANP082B - GULF1PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP082B.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(16).
           05  MANP-CARGO-CLASS           PIC X(4).
           05  MANP-VESSEL-NAME           PIC X(40).
           05  MANP-PERIL-CODE            PIC X(4).
           05  MANP-VOYAGE-REF            PIC X(16).
           05  MANP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANP-CREATED-BY            PIC X(12).
           05  MANP-PORT-OF-DISCHARGE     PIC X(5).
           05  MANP-REMARKS               PIC X(120).
           05  MANP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANP-FILLER          PIC X(27).
