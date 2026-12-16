      * ==================================================================
      * COPYBOOK : CLAP056P - EMEA1PROJECT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP056P.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAIM-NO              PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(10).
           05  CLAP-LIEN-FLAG             PIC X.
           05  CLAP-COUNTRY-CODE          PIC X(2).
           05  CLAP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-VESSEL-NAME           PIC X(40).
           05  CLAP-CARGO-CLASS           PIC X(4).
           05  CLAP-SURVEYOR-REF          PIC X(12).
           05  CLAP-PERIL-CODE            PIC X(4).
           05  CLAP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAP-PORT-OF-LOADING       PIC X(5).
           05  CLAP-EFFECTIVE-DATE        PIC 9(8).
           05  CLAP-EFFECTIVE-DATE-R REDEFINES CLAP-EFFECTIVE-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-FILLER          PIC X(17).
