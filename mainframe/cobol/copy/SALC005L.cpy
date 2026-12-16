      * ==================================================================
      * COPYBOOK : SALC005L - CARGO SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALC005L.
           05  SALC-REC-TYPE        PIC X(2).
           05  SALC-SALVAGE-NO            PIC X(12).
           05  SALC-CARGO-REF             PIC X(12).
           05  SALC-COUNTRY-CODE          PIC X(2).
           05  SALC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALC-CREATED-BY            PIC X(12).
           05  SALC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALC-CANCELLED-FLAG        PIC X.
           05  SALC-UPDATED-TS            PIC X(26).
           05  SALC-PRIORITY              PIC S9(9) COMP.
           05  SALC-REMARKS               PIC X(120).
           05  SALC-VOYAGE-REF            PIC X(16).
           05  SALC-CARGO-CLASS           PIC X(4).
           05  SALC-FILLER          PIC X(25).
