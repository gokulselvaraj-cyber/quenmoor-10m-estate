      * ==================================================================
      * COPYBOOK : TREL074W - NORDIC1LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL074W.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(12).
           05  TREL-CARGO-CLASS           PIC X(4).
           05  TREL-STATUS-CODE           PIC X(3).
           05  TREL-LINE-COUNT            PIC S9(9) COMP.
           05  TREL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREL-UPDATED-TS            PIC X(26).
           05  TREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREL-PORT-OF-DISCHARGE     PIC X(5).
           05  TREL-CURRENCY-CODE         PIC X(3).
           05  TREL-PERIL-CODE            PIC X(4).
           05  TREL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREL-APPROVED-FLAG         PIC X.
           05  TREL-FILLER          PIC X(24).
