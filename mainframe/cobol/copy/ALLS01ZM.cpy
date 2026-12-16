      * ==================================================================
      * COPYBOOK : ALLS01ZM - AMER STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS01ZM.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(16).
           05  ALLS-CURRENCY-CODE         PIC X(3).
           05  ALLS-SURVEYOR-REF          PIC X(12).
           05  ALLS-EFFECTIVE-DATE        PIC 9(8).
           05  ALLS-EFFECTIVE-DATE-R REDEFINES ALLS-EFFECTIVE-DATE.
               10  ALLS-YYYY  PIC 9(4).
               10  ALLS-MM    PIC 99.
               10  ALLS-DD    PIC 99.
           05  ALLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLS-CARGO-CLASS           PIC X(4).
           05  ALLS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLS-SETTLEMENT-DATE       PIC 9(8).
           05  ALLS-SETTLEMENT-DATE-R REDEFINES ALLS-SETTLEMENT-DATE.
               10  ALLS-YYYY  PIC 9(4).
               10  ALLS-MM    PIC 99.
               10  ALLS-DD    PIC 99.
           05  ALLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLS-UPDATED-TS            PIC X(26).
           05  ALLS-STATUS-CODE           PIC X(3).
           05  ALLS-PORT-OF-LOADING       PIC X(5).
           05  ALLS-FILLER          PIC X(26).
