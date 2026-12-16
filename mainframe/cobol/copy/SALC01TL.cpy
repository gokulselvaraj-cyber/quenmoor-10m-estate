      * ==================================================================
      * COPYBOOK : SALC01TL - AMER CARGO SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALC01TL.
           05  SALC-REC-TYPE        PIC X(2).
           05  SALC-SALVAGE-NO            PIC X(12).
           05  SALC-CARGO-REF             PIC X(10).
           05  SALC-CANCELLED-FLAG        PIC X.
           05  SALC-EXPIRY-DATE           PIC 9(8).
           05  SALC-EXPIRY-DATE-R REDEFINES SALC-EXPIRY-DATE.
               10  SALC-YYYY  PIC 9(4).
               10  SALC-MM    PIC 99.
               10  SALC-DD    PIC 99.
           05  SALC-LIEN-FLAG             PIC X.
           05  SALC-STATUS-CODE           PIC X(3).
           05  SALC-PRIORITY              PIC S9(9) COMP.
           05  SALC-REMARKS               PIC X(120).
           05  SALC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALC-PERIL-CODE            PIC X(4).
           05  SALC-FILLER          PIC X(25).
