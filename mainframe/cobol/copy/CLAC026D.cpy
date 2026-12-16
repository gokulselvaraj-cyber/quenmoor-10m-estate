      * ==================================================================
      * COPYBOOK : CLAC026D - AMER CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC026D.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(12).
           05  CLAC-INSURED-NAME          PIC X(60).
           05  CLAC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAC-TREATY-REF            PIC X(12).
           05  CLAC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAC-APPROVED-FLAG         PIC X.
           05  CLAC-EFFECTIVE-DATE        PIC 9(8).
           05  CLAC-EFFECTIVE-DATE-R REDEFINES CLAC-EFFECTIVE-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-UPDATED-TS            PIC X(26).
           05  CLAC-BROKER-REF            PIC X(14).
           05  CLAC-FILLER          PIC X(29).
