      * ==================================================================
      * COPYBOOK : RETH031W - IBERIA HULL RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETH031W.
           05  RETH-REC-TYPE        PIC X(2).
           05  RETH-RETROCESSION-NO       PIC X(12).
           05  RETH-HULL-REF              PIC X(16).
           05  RETH-CANCELLED-FLAG        PIC X.
           05  RETH-QUANTITY              PIC S9(9) COMP.
           05  RETH-CONTACT-EMAIL         PIC X(80).
           05  RETH-PERIL-CODE            PIC X(4).
           05  RETH-CARGO-CLASS           PIC X(4).
           05  RETH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETH-EXPIRY-DATE           PIC 9(8).
           05  RETH-EXPIRY-DATE-R REDEFINES RETH-EXPIRY-DATE.
               10  RETH-YYYY  PIC 9(4).
               10  RETH-MM    PIC 99.
               10  RETH-DD    PIC 99.
           05  RETH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETH-LIEN-FLAG             PIC X.
           05  RETH-TREATY-REF            PIC X(12).
           05  RETH-INSURED-NAME          PIC X(60).
           05  RETH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETH-FILLER          PIC X(36).
