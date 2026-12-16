      * ==================================================================
      * COPYBOOK : ACCS02JA - NORDIC STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS02JA.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(16).
           05  ACCS-REMARKS               PIC X(120).
           05  ACCS-PERIL-CODE            PIC X(4).
           05  ACCS-BROKER-REF            PIC X(14).
           05  ACCS-EXPIRY-DATE           PIC 9(8).
           05  ACCS-EXPIRY-DATE-R REDEFINES ACCS-EXPIRY-DATE.
               10  ACCS-YYYY  PIC 9(4).
               10  ACCS-MM    PIC 99.
               10  ACCS-DD    PIC 99.
           05  ACCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCS-CARGO-CLASS           PIC X(4).
           05  ACCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCS-FILLER          PIC X(38).
