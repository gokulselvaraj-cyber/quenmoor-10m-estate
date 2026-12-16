      * ==================================================================
      * COPYBOOK : RENC07KT - IBERIA1CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC07KT.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(12).
           05  RENC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENC-VESSEL-NAME           PIC X(40).
           05  RENC-STATUS-CODE           PIC X(3).
           05  RENC-TREATY-REF            PIC X(12).
           05  RENC-SETTLEMENT-DATE       PIC 9(8).
           05  RENC-SETTLEMENT-DATE-R REDEFINES RENC-SETTLEMENT-DATE.
               10  RENC-YYYY  PIC 9(4).
               10  RENC-MM    PIC 99.
               10  RENC-DD    PIC 99.
           05  RENC-CANCELLED-FLAG        PIC X.
           05  RENC-PERIL-CODE            PIC X(4).
           05  RENC-PRIORITY              PIC S9(9) COMP.
           05  RENC-LINE-COUNT            PIC S9(9) COMP.
           05  RENC-APPROVED-FLAG         PIC X.
           05  RENC-FILLER          PIC X(21).
