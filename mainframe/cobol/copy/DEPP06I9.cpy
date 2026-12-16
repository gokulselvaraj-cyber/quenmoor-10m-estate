      * ==================================================================
      * COPYBOOK : DEPP06I9 - AMER1PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP06I9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(10).
           05  DEPP-SURVEYOR-REF          PIC X(12).
           05  DEPP-REMARKS               PIC X(120).
           05  DEPP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPP-SETTLEMENT-DATE       PIC 9(8).
           05  DEPP-SETTLEMENT-DATE-R REDEFINES DEPP-SETTLEMENT-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPP-EFFECTIVE-DATE        PIC 9(8).
           05  DEPP-EFFECTIVE-DATE-R REDEFINES DEPP-EFFECTIVE-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-LIEN-FLAG             PIC X.
           05  DEPP-EXPIRY-DATE           PIC 9(8).
           05  DEPP-EXPIRY-DATE-R REDEFINES DEPP-EXPIRY-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPP-APPROVED-FLAG         PIC X.
           05  DEPP-FILLER          PIC X(25).
