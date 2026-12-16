      * ==================================================================
      * COPYBOOK : RENC00CT - CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC00CT.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(16).
           05  RENC-SURVEYOR-REF          PIC X(12).
           05  RENC-LINE-COUNT            PIC S9(9) COMP.
           05  RENC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENC-CARGO-CLASS           PIC X(4).
           05  RENC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-PERIL-CODE            PIC X(4).
           05  RENC-INSURED-NAME          PIC X(60).
           05  RENC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENC-FILLER          PIC X(21).
