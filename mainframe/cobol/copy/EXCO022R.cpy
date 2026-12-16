      * ==================================================================
      * COPYBOOK : EXCO022R - AMER OFFSHORE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO022R.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCESS-NO             PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(16).
           05  EXCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCO-SURVEYOR-REF          PIC X(12).
           05  EXCO-CARGO-CLASS           PIC X(4).
           05  EXCO-CREATED-TS            PIC X(26).
           05  EXCO-APPROVED-FLAG         PIC X.
           05  EXCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCO-EXPIRY-DATE           PIC 9(8).
           05  EXCO-EXPIRY-DATE-R REDEFINES EXCO-EXPIRY-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-CANCELLED-FLAG        PIC X.
           05  EXCO-TREATY-REF            PIC X(12).
           05  EXCO-LINE-COUNT            PIC S9(9) COMP.
           05  EXCO-FILLER          PIC X(19).
