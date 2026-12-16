      * ==================================================================
      * COPYBOOK : DEPF03EL - GULF FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF03EL.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(10).
           05  DEPF-CURRENCY-CODE         PIC X(3).
           05  DEPF-EFFECTIVE-DATE        PIC 9(8).
           05  DEPF-EFFECTIVE-DATE-R REDEFINES DEPF-EFFECTIVE-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-LIEN-FLAG             PIC X.
           05  DEPF-INSURED-NAME          PIC X(60).
           05  DEPF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPF-CARGO-CLASS           PIC X(4).
           05  DEPF-STATUS-CODE           PIC X(3).
           05  DEPF-UPDATED-TS            PIC X(26).
           05  DEPF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPF-CANCELLED-FLAG        PIC X.
           05  DEPF-FILLER          PIC X(37).
