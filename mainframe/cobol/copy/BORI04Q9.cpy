      * ==================================================================
      * COPYBOOK : BORI04Q9 - LEVANT INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI04Q9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(10).
           05  BORI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORI-EXPIRY-DATE           PIC 9(8).
           05  BORI-EXPIRY-DATE-R REDEFINES BORI-EXPIRY-DATE.
               10  BORI-YYYY  PIC 9(4).
               10  BORI-MM    PIC 99.
               10  BORI-DD    PIC 99.
           05  BORI-UPDATED-TS            PIC X(26).
           05  BORI-COUNTRY-CODE          PIC X(2).
           05  BORI-APPROVED-FLAG         PIC X.
           05  BORI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORI-SETTLEMENT-DATE       PIC 9(8).
           05  BORI-SETTLEMENT-DATE-R REDEFINES BORI-SETTLEMENT-DATE.
               10  BORI-YYYY  PIC 9(4).
               10  BORI-MM    PIC 99.
               10  BORI-DD    PIC 99.
           05  BORI-CARGO-CLASS           PIC X(4).
           05  BORI-TREATY-REF            PIC X(12).
           05  BORI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORI-FILLER          PIC X(25).
