      * ==================================================================
      * COPYBOOK : RENC01GT - APAC CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC01GT.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(10).
           05  RENC-PERIL-CODE            PIC X(4).
           05  RENC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-CURRENCY-CODE         PIC X(3).
           05  RENC-LINE-COUNT            PIC S9(9) COMP.
           05  RENC-PORT-OF-LOADING       PIC X(5).
           05  RENC-SURVEYOR-REF          PIC X(12).
           05  RENC-CARGO-CLASS           PIC X(4).
           05  RENC-CREATED-TS            PIC X(26).
           05  RENC-APPROVED-FLAG         PIC X.
           05  RENC-REMARKS               PIC X(120).
           05  RENC-PRIORITY              PIC S9(9) COMP.
           05  RENC-CANCELLED-FLAG        PIC X.
           05  RENC-FILLER          PIC X(21).
