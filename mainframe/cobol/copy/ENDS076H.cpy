      * ==================================================================
      * COPYBOOK : ENDS076H - NORDIC1STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS076H.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(16).
           05  ENDS-EXPIRY-DATE           PIC 9(8).
           05  ENDS-EXPIRY-DATE-R REDEFINES ENDS-EXPIRY-DATE.
               10  ENDS-YYYY  PIC 9(4).
               10  ENDS-MM    PIC 99.
               10  ENDS-DD    PIC 99.
           05  ENDS-PERIL-CODE            PIC X(4).
           05  ENDS-QUANTITY              PIC S9(9) COMP.
           05  ENDS-SETTLEMENT-DATE       PIC 9(8).
           05  ENDS-SETTLEMENT-DATE-R REDEFINES ENDS-SETTLEMENT-DATE.
               10  ENDS-YYYY  PIC 9(4).
               10  ENDS-MM    PIC 99.
               10  ENDS-DD    PIC 99.
           05  ENDS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDS-EFFECTIVE-DATE        PIC 9(8).
           05  ENDS-EFFECTIVE-DATE-R REDEFINES ENDS-EFFECTIVE-DATE.
               10  ENDS-YYYY  PIC 9(4).
               10  ENDS-MM    PIC 99.
               10  ENDS-DD    PIC 99.
           05  ENDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDS-UPDATED-TS            PIC X(26).
           05  ENDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDS-FILLER          PIC X(33).
