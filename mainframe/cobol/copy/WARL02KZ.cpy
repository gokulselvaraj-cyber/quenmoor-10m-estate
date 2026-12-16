      * ==================================================================
      * COPYBOOK : WARL02KZ - NORDIC LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL02KZ.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(16).
           05  WARL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARL-CARGO-CLASS           PIC X(4).
           05  WARL-REMARKS               PIC X(120).
           05  WARL-PORT-OF-LOADING       PIC X(5).
           05  WARL-LINE-COUNT            PIC S9(9) COMP.
           05  WARL-CREATED-TS            PIC X(26).
           05  WARL-EXPIRY-DATE           PIC 9(8).
           05  WARL-EXPIRY-DATE-R REDEFINES WARL-EXPIRY-DATE.
               10  WARL-YYYY  PIC 9(4).
               10  WARL-MM    PIC 99.
               10  WARL-DD    PIC 99.
           05  WARL-FILLER          PIC X(27).
