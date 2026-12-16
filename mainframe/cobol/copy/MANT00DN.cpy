      * ==================================================================
      * COPYBOOK : MANT00DN - TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT00DN.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(10).
           05  MANT-EXPIRY-DATE           PIC 9(8).
           05  MANT-EXPIRY-DATE-R REDEFINES MANT-EXPIRY-DATE.
               10  MANT-YYYY  PIC 9(4).
               10  MANT-MM    PIC 99.
               10  MANT-DD    PIC 99.
           05  MANT-PRIORITY              PIC S9(9) COMP.
           05  MANT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANT-CARGO-CLASS           PIC X(4).
           05  MANT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANT-PORT-OF-LOADING       PIC X(5).
           05  MANT-CANCELLED-FLAG        PIC X.
           05  MANT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANT-COUNTRY-CODE          PIC X(2).
           05  MANT-FILLER          PIC X(27).
