      * ==================================================================
      * COPYBOOK : CLAP04Z6 - LEVANT PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP04Z6.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(10).
           05  CLAP-LINE-COUNT            PIC S9(9) COMP.
           05  CLAP-PERIL-CODE            PIC X(4).
           05  CLAP-EXPIRY-DATE           PIC 9(8).
           05  CLAP-EXPIRY-DATE-R REDEFINES CLAP-EXPIRY-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAP-CARGO-CLASS           PIC X(4).
           05  CLAP-CANCELLED-FLAG        PIC X.
           05  CLAP-SURVEYOR-REF          PIC X(12).
           05  CLAP-BROKER-REF            PIC X(14).
           05  CLAP-FILLER          PIC X(34).
