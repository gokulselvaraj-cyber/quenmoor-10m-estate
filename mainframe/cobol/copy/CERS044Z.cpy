      * ==================================================================
      * COPYBOOK : CERS044Z - BALTIC STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS044Z.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(10).
           05  CERS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERS-SETTLEMENT-DATE       PIC 9(8).
           05  CERS-SETTLEMENT-DATE-R REDEFINES CERS-SETTLEMENT-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-QUANTITY              PIC S9(9) COMP.
           05  CERS-CARGO-CLASS           PIC X(4).
           05  CERS-REMARKS               PIC X(120).
           05  CERS-PORT-OF-DISCHARGE     PIC X(5).
           05  CERS-TREATY-REF            PIC X(12).
           05  CERS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERS-APPROVED-FLAG         PIC X.
           05  CERS-EFFECTIVE-DATE        PIC 9(8).
           05  CERS-EFFECTIVE-DATE-R REDEFINES CERS-EFFECTIVE-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-CANCELLED-FLAG        PIC X.
           05  CERS-FILLER          PIC X(27).
