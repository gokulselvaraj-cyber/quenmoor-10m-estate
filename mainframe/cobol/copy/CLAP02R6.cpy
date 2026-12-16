      * ==================================================================
      * COPYBOOK : CLAP02R6 - NORDIC PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP02R6.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(10).
           05  CLAP-LIEN-FLAG             PIC X.
           05  CLAP-EXPIRY-DATE           PIC 9(8).
           05  CLAP-EXPIRY-DATE-R REDEFINES CLAP-EXPIRY-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-INSURED-NAME          PIC X(60).
           05  CLAP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAP-CARGO-CLASS           PIC X(4).
           05  CLAP-VESSEL-NAME           PIC X(40).
           05  CLAP-PRIORITY              PIC S9(9) COMP.
           05  CLAP-EFFECTIVE-DATE        PIC 9(8).
           05  CLAP-EFFECTIVE-DATE-R REDEFINES CLAP-EFFECTIVE-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-FILLER          PIC X(34).
