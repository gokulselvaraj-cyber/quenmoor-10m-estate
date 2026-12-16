      * ==================================================================
      * COPYBOOK : BINO0214 - AMER OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO0214.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(12).
           05  BINO-APPROVED-FLAG         PIC X.
           05  BINO-PRIORITY              PIC S9(9) COMP.
           05  BINO-CARGO-CLASS           PIC X(4).
           05  BINO-TREATY-REF            PIC X(12).
           05  BINO-QUANTITY              PIC S9(9) COMP.
           05  BINO-EFFECTIVE-DATE        PIC 9(8).
           05  BINO-EFFECTIVE-DATE-R REDEFINES BINO-EFFECTIVE-DATE.
               10  BINO-YYYY  PIC 9(4).
               10  BINO-MM    PIC 99.
               10  BINO-DD    PIC 99.
           05  BINO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINO-REMARKS               PIC X(120).
           05  BINO-SETTLEMENT-DATE       PIC 9(8).
           05  BINO-SETTLEMENT-DATE-R REDEFINES BINO-SETTLEMENT-DATE.
               10  BINO-YYYY  PIC 9(4).
               10  BINO-MM    PIC 99.
               10  BINO-DD    PIC 99.
           05  BINO-PERIL-CODE            PIC X(4).
           05  BINO-STATUS-CODE           PIC X(3).
           05  BINO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINO-FILLER          PIC X(32).
