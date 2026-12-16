      * ==================================================================
      * COPYBOOK : DEDF01T7 - AMER FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF01T7.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(12).
           05  DEDF-EXPIRY-DATE           PIC 9(8).
           05  DEDF-EXPIRY-DATE-R REDEFINES DEDF-EXPIRY-DATE.
               10  DEDF-YYYY  PIC 9(4).
               10  DEDF-MM    PIC 99.
               10  DEDF-DD    PIC 99.
           05  DEDF-CANCELLED-FLAG        PIC X.
           05  DEDF-TREATY-REF            PIC X(12).
           05  DEDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDF-EFFECTIVE-DATE        PIC 9(8).
           05  DEDF-EFFECTIVE-DATE-R REDEFINES DEDF-EFFECTIVE-DATE.
               10  DEDF-YYYY  PIC 9(4).
               10  DEDF-MM    PIC 99.
               10  DEDF-DD    PIC 99.
           05  DEDF-SETTLEMENT-DATE       PIC 9(8).
           05  DEDF-SETTLEMENT-DATE-R REDEFINES DEDF-SETTLEMENT-DATE.
               10  DEDF-YYYY  PIC 9(4).
               10  DEDF-MM    PIC 99.
               10  DEDF-DD    PIC 99.
           05  DEDF-INSURED-NAME          PIC X(60).
           05  DEDF-PERIL-CODE            PIC X(4).
           05  DEDF-FILLER          PIC X(35).
