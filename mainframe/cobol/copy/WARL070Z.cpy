      * ==================================================================
      * COPYBOOK : WARL070Z - NORDIC1LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL070Z.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(10).
           05  WARL-CARGO-CLASS           PIC X(4).
           05  WARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARL-CURRENCY-CODE         PIC X(3).
           05  WARL-STATUS-CODE           PIC X(3).
           05  WARL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARL-CREATED-BY            PIC X(12).
           05  WARL-CONTACT-EMAIL         PIC X(80).
           05  WARL-VESSEL-NAME           PIC X(40).
           05  WARL-PERIL-CODE            PIC X(4).
           05  WARL-LINE-COUNT            PIC S9(9) COMP.
           05  WARL-BROKER-REF            PIC X(14).
           05  WARL-UPDATED-TS            PIC X(26).
           05  WARL-FILLER          PIC X(27).
