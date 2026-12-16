      * ==================================================================
      * COPYBOOK : INSL049Y - BALTIC LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL049Y.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-PERIL-CODE            PIC X(4).
           05  INSL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-TREATY-REF            PIC X(12).
           05  INSL-EXPIRY-DATE           PIC 9(8).
           05  INSL-EXPIRY-DATE-R REDEFINES INSL-EXPIRY-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSL-FILLER          PIC X(38).
