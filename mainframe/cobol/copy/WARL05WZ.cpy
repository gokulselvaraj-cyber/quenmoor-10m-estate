      * ==================================================================
      * COPYBOOK : WARL05WZ - APAC1LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL05WZ.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(10).
           05  WARL-UPDATED-TS            PIC X(26).
           05  WARL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARL-COUNTRY-CODE          PIC X(2).
           05  WARL-TREATY-REF            PIC X(12).
           05  WARL-SURVEYOR-REF          PIC X(12).
           05  WARL-QUANTITY              PIC S9(9) COMP.
           05  WARL-SETTLEMENT-DATE       PIC 9(8).
           05  WARL-SETTLEMENT-DATE-R REDEFINES WARL-SETTLEMENT-DATE.
               10  WARL-YYYY  PIC 9(4).
               10  WARL-MM    PIC 99.
               10  WARL-DD    PIC 99.
           05  WARL-FILLER          PIC X(27).
