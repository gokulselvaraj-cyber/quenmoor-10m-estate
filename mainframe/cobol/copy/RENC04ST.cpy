      * ==================================================================
      * COPYBOOK : RENC04ST - LEVANT CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC04ST.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(16).
           05  RENC-CURRENCY-CODE         PIC X(3).
           05  RENC-CREATED-BY            PIC X(12).
           05  RENC-REMARKS               PIC X(120).
           05  RENC-VOYAGE-REF            PIC X(16).
           05  RENC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENC-APPROVED-FLAG         PIC X.
           05  RENC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENC-SURVEYOR-REF          PIC X(12).
           05  RENC-LIEN-FLAG             PIC X.
           05  RENC-CARGO-CLASS           PIC X(4).
           05  RENC-STATUS-CODE           PIC X(3).
           05  RENC-CANCELLED-FLAG        PIC X.
           05  RENC-FILLER          PIC X(21).
