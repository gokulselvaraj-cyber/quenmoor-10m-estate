      * ==================================================================
      * COPYBOOK : DEPC06TX - NORDIC1CARGO DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPC06TX.
           05  DEPC-REC-TYPE        PIC X(2).
           05  DEPC-DEPOT-NO              PIC X(12).
           05  DEPC-CARGO-REF             PIC X(10).
           05  DEPC-EXPIRY-DATE           PIC 9(8).
           05  DEPC-EXPIRY-DATE-R REDEFINES DEPC-EXPIRY-DATE.
               10  DEPC-YYYY  PIC 9(4).
               10  DEPC-MM    PIC 99.
               10  DEPC-DD    PIC 99.
           05  DEPC-SURVEYOR-REF          PIC X(12).
           05  DEPC-SETTLEMENT-DATE       PIC 9(8).
           05  DEPC-SETTLEMENT-DATE-R REDEFINES DEPC-SETTLEMENT-DATE.
               10  DEPC-YYYY  PIC 9(4).
               10  DEPC-MM    PIC 99.
               10  DEPC-DD    PIC 99.
           05  DEPC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPC-QUANTITY              PIC S9(9) COMP.
           05  DEPC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPC-COUNTRY-CODE          PIC X(2).
           05  DEPC-REMARKS               PIC X(120).
           05  DEPC-CANCELLED-FLAG        PIC X.
           05  DEPC-CURRENCY-CODE         PIC X(3).
           05  DEPC-APPROVED-FLAG         PIC X.
           05  DEPC-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPC-FILLER          PIC X(37).
