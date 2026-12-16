      * ==================================================================
      * COPYBOOK : CESC059V - EMEA1CARGO CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESC059V.
           05  CESC-REC-TYPE        PIC X(2).
           05  CESC-CESSION-NO            PIC X(12).
           05  CESC-CARGO-REF             PIC X(12).
           05  CESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESC-CREATED-TS            PIC X(26).
           05  CESC-EXPIRY-DATE           PIC 9(8).
           05  CESC-EXPIRY-DATE-R REDEFINES CESC-EXPIRY-DATE.
               10  CESC-YYYY  PIC 9(4).
               10  CESC-MM    PIC 99.
               10  CESC-DD    PIC 99.
           05  CESC-PORT-OF-LOADING       PIC X(5).
           05  CESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESC-STATUS-CODE           PIC X(3).
           05  CESC-TREATY-REF            PIC X(12).
           05  CESC-LINE-COUNT            PIC S9(9) COMP.
           05  CESC-REMARKS               PIC X(120).
           05  CESC-LIEN-FLAG             PIC X.
           05  CESC-UPDATED-TS            PIC X(26).
           05  CESC-FILLER          PIC X(35).
