      * ==================================================================
      * COPYBOOK : EXPC06U9 - NORDIC1CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC06U9.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(16).
           05  EXPC-STATUS-CODE           PIC X(3).
           05  EXPC-SETTLEMENT-DATE       PIC 9(8).
           05  EXPC-SETTLEMENT-DATE-R REDEFINES EXPC-SETTLEMENT-DATE.
               10  EXPC-YYYY  PIC 9(4).
               10  EXPC-MM    PIC 99.
               10  EXPC-DD    PIC 99.
           05  EXPC-INSURED-NAME          PIC X(60).
           05  EXPC-CREATED-TS            PIC X(26).
           05  EXPC-PERIL-CODE            PIC X(4).
           05  EXPC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPC-CONTACT-EMAIL         PIC X(80).
           05  EXPC-FILLER          PIC X(25).
