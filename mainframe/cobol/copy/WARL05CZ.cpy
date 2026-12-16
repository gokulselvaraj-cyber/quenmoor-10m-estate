      * ==================================================================
      * COPYBOOK : WARL05CZ - EMEA1LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL05CZ.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(16).
           05  WARL-CREATED-TS            PIC X(26).
           05  WARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARL-VESSEL-NAME           PIC X(40).
           05  WARL-SURVEYOR-REF          PIC X(12).
           05  WARL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARL-CARGO-CLASS           PIC X(4).
           05  WARL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARL-TREATY-REF            PIC X(12).
           05  WARL-LINE-COUNT            PIC S9(9) COMP.
           05  WARL-CURRENCY-CODE         PIC X(3).
           05  WARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARL-FILLER          PIC X(27).
