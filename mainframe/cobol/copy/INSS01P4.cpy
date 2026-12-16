      * ==================================================================
      * COPYBOOK : INSS01P4 - AMER STORAGE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS01P4.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSTALMENT-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-CURRENCY-CODE         PIC X(3).
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-STATUS-CODE           PIC X(3).
           05  INSS-CANCELLED-FLAG        PIC X.
           05  INSS-CARGO-CLASS           PIC X(4).
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSS-PERIL-CODE            PIC X(4).
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-TREATY-REF            PIC X(12).
           05  INSS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSS-EFFECTIVE-DATE        PIC 9(8).
           05  INSS-EFFECTIVE-DATE-R REDEFINES INSS-EFFECTIVE-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-FILLER          PIC X(32).
