      * ==================================================================
      * COPYBOOK : ALLC040Y - BALTIC CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC040Y.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(16).
           05  ALLC-REMARKS               PIC X(120).
           05  ALLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLC-CONTACT-EMAIL         PIC X(80).
           05  ALLC-UPDATED-TS            PIC X(26).
           05  ALLC-APPROVED-FLAG         PIC X.
           05  ALLC-EXPIRY-DATE           PIC 9(8).
           05  ALLC-EXPIRY-DATE-R REDEFINES ALLC-EXPIRY-DATE.
               10  ALLC-YYYY  PIC 9(4).
               10  ALLC-MM    PIC 99.
               10  ALLC-DD    PIC 99.
           05  ALLC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLC-PORT-OF-LOADING       PIC X(5).
           05  ALLC-BROKER-REF            PIC X(14).
           05  ALLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLC-CREATED-TS            PIC X(26).
           05  ALLC-FILLER          PIC X(26).
