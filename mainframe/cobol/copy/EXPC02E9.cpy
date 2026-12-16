      * ==================================================================
      * COPYBOOK : EXPC02E9 - NORDIC CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC02E9.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(16).
           05  EXPC-CANCELLED-FLAG        PIC X.
           05  EXPC-LINE-COUNT            PIC S9(9) COMP.
           05  EXPC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPC-CURRENCY-CODE         PIC X(3).
           05  EXPC-CARGO-CLASS           PIC X(4).
           05  EXPC-QUANTITY              PIC S9(9) COMP.
           05  EXPC-SURVEYOR-REF          PIC X(12).
           05  EXPC-FILLER          PIC X(25).
