      * ==================================================================
      * COPYBOOK : RENC070T - NORDIC1CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC070T.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(16).
           05  RENC-LIEN-FLAG             PIC X.
           05  RENC-TREATY-REF            PIC X(12).
           05  RENC-CARGO-CLASS           PIC X(4).
           05  RENC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-BROKER-REF            PIC X(14).
           05  RENC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENC-QUANTITY              PIC S9(9) COMP.
           05  RENC-PORT-OF-DISCHARGE     PIC X(5).
           05  RENC-FILLER          PIC X(21).
