      * ==================================================================
      * COPYBOOK : CLAP042P - BALTIC PROJECT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP042P.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAIM-NO              PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(12).
           05  CLAP-SETTLEMENT-DATE       PIC 9(8).
           05  CLAP-SETTLEMENT-DATE-R REDEFINES CLAP-SETTLEMENT-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-CARGO-CLASS           PIC X(4).
           05  CLAP-CREATED-BY            PIC X(12).
           05  CLAP-EXPIRY-DATE           PIC 9(8).
           05  CLAP-EXPIRY-DATE-R REDEFINES CLAP-EXPIRY-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-VESSEL-NAME           PIC X(40).
           05  CLAP-APPROVED-FLAG         PIC X.
           05  CLAP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAP-UPDATED-TS            PIC X(26).
           05  CLAP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAP-FILLER          PIC X(17).
