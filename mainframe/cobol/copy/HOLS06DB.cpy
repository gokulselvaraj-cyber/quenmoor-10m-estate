      * ==================================================================
      * COPYBOOK : HOLS06DB - AMER1STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS06DB.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(16).
           05  HOLS-BROKER-REF            PIC X(14).
           05  HOLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-EXPIRY-DATE           PIC 9(8).
           05  HOLS-EXPIRY-DATE-R REDEFINES HOLS-EXPIRY-DATE.
               10  HOLS-YYYY  PIC 9(4).
               10  HOLS-MM    PIC 99.
               10  HOLS-DD    PIC 99.
           05  HOLS-LIEN-FLAG             PIC X.
           05  HOLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLS-CARGO-CLASS           PIC X(4).
           05  HOLS-INSURED-NAME          PIC X(60).
           05  HOLS-EFFECTIVE-DATE        PIC 9(8).
           05  HOLS-EFFECTIVE-DATE-R REDEFINES HOLS-EFFECTIVE-DATE.
               10  HOLS-YYYY  PIC 9(4).
               10  HOLS-MM    PIC 99.
               10  HOLS-DD    PIC 99.
           05  HOLS-CREATED-TS            PIC X(26).
           05  HOLS-FILLER          PIC X(39).
