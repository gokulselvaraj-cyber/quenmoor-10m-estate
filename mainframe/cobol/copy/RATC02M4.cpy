      * ==================================================================
      * COPYBOOK : RATC02M4 - NORDIC CARGO RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATC02M4.
           05  RATC-REC-TYPE        PIC X(2).
           05  RATC-RATE-NO               PIC X(12).
           05  RATC-CARGO-REF             PIC X(12).
           05  RATC-PORT-OF-DISCHARGE     PIC X(5).
           05  RATC-SETTLEMENT-DATE       PIC 9(8).
           05  RATC-SETTLEMENT-DATE-R REDEFINES RATC-SETTLEMENT-DATE.
               10  RATC-YYYY  PIC 9(4).
               10  RATC-MM    PIC 99.
               10  RATC-DD    PIC 99.
           05  RATC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATC-CANCELLED-FLAG        PIC X.
           05  RATC-PERIL-CODE            PIC X(4).
           05  RATC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATC-VESSEL-NAME           PIC X(40).
           05  RATC-FILLER          PIC X(20).
