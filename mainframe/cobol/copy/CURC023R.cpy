      * ==================================================================
      * COPYBOOK : CURC023R - AMER CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC023R.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(10).
           05  CURC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURC-TREATY-REF            PIC X(12).
           05  CURC-CANCELLED-FLAG        PIC X.
           05  CURC-APPROVED-FLAG         PIC X.
           05  CURC-EXPIRY-DATE           PIC 9(8).
           05  CURC-EXPIRY-DATE-R REDEFINES CURC-EXPIRY-DATE.
               10  CURC-YYYY  PIC 9(4).
               10  CURC-MM    PIC 99.
               10  CURC-DD    PIC 99.
           05  CURC-REMARKS               PIC X(120).
           05  CURC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURC-PRIORITY              PIC S9(9) COMP.
           05  CURC-CREATED-TS            PIC X(26).
           05  CURC-UPDATED-TS            PIC X(26).
           05  CURC-FILLER          PIC X(31).
