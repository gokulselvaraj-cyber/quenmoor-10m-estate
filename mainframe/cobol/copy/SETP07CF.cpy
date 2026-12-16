      * ==================================================================
      * COPYBOOK : SETP07CF - IBERIA1PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP07CF.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(12).
           05  SETP-LIEN-FLAG             PIC X.
           05  SETP-CANCELLED-FLAG        PIC X.
           05  SETP-EXPIRY-DATE           PIC 9(8).
           05  SETP-EXPIRY-DATE-R REDEFINES SETP-EXPIRY-DATE.
               10  SETP-YYYY  PIC 9(4).
               10  SETP-MM    PIC 99.
               10  SETP-DD    PIC 99.
           05  SETP-SETTLEMENT-DATE       PIC 9(8).
           05  SETP-SETTLEMENT-DATE-R REDEFINES SETP-SETTLEMENT-DATE.
               10  SETP-YYYY  PIC 9(4).
               10  SETP-MM    PIC 99.
               10  SETP-DD    PIC 99.
           05  SETP-SURVEYOR-REF          PIC X(12).
           05  SETP-CREATED-BY            PIC X(12).
           05  SETP-CARGO-CLASS           PIC X(4).
           05  SETP-VESSEL-NAME           PIC X(40).
           05  SETP-PERIL-CODE            PIC X(4).
           05  SETP-INSURED-NAME          PIC X(60).
           05  SETP-QUANTITY              PIC S9(9) COMP.
           05  SETP-FILLER          PIC X(31).
