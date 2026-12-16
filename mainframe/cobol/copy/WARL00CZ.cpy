      * ==================================================================
      * COPYBOOK : WARL00CZ - LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL00CZ.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(12).
           05  WARL-CREATED-BY            PIC X(12).
           05  WARL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARL-PORT-OF-LOADING       PIC X(5).
           05  WARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARL-CANCELLED-FLAG        PIC X.
           05  WARL-STATUS-CODE           PIC X(3).
           05  WARL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARL-SETTLEMENT-DATE       PIC 9(8).
           05  WARL-SETTLEMENT-DATE-R REDEFINES WARL-SETTLEMENT-DATE.
               10  WARL-YYYY  PIC 9(4).
               10  WARL-MM    PIC 99.
               10  WARL-DD    PIC 99.
           05  WARL-FILLER          PIC X(27).
