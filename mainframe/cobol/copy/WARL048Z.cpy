      * ==================================================================
      * COPYBOOK : WARL048Z - BALTIC LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL048Z.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(10).
           05  WARL-PERIL-CODE            PIC X(4).
           05  WARL-VOYAGE-REF            PIC X(16).
           05  WARL-CANCELLED-FLAG        PIC X.
           05  WARL-INSURED-NAME          PIC X(60).
           05  WARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARL-CARGO-CLASS           PIC X(4).
           05  WARL-REMARKS               PIC X(120).
           05  WARL-COUNTRY-CODE          PIC X(2).
           05  WARL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARL-FILLER          PIC X(27).
