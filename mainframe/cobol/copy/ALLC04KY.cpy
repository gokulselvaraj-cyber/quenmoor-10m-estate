      * ==================================================================
      * COPYBOOK : ALLC04KY - LEVANT CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC04KY.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(12).
           05  ALLC-STATUS-CODE           PIC X(3).
           05  ALLC-VOYAGE-REF            PIC X(16).
           05  ALLC-SETTLEMENT-DATE       PIC 9(8).
           05  ALLC-SETTLEMENT-DATE-R REDEFINES ALLC-SETTLEMENT-DATE.
               10  ALLC-YYYY  PIC 9(4).
               10  ALLC-MM    PIC 99.
               10  ALLC-DD    PIC 99.
           05  ALLC-TREATY-REF            PIC X(12).
           05  ALLC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLC-EXPIRY-DATE           PIC 9(8).
           05  ALLC-EXPIRY-DATE-R REDEFINES ALLC-EXPIRY-DATE.
               10  ALLC-YYYY  PIC 9(4).
               10  ALLC-MM    PIC 99.
               10  ALLC-DD    PIC 99.
           05  ALLC-VESSEL-NAME           PIC X(40).
           05  ALLC-UPDATED-TS            PIC X(26).
           05  ALLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLC-FILLER          PIC X(26).
