      * ==================================================================
      * COPYBOOK : CLAP04MP - LEVANT PROJECT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP04MP.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAIM-NO              PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(12).
           05  CLAP-EXPIRY-DATE           PIC 9(8).
           05  CLAP-EXPIRY-DATE-R REDEFINES CLAP-EXPIRY-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-LIEN-FLAG             PIC X.
           05  CLAP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-CARGO-CLASS           PIC X(4).
           05  CLAP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAP-PORT-OF-LOADING       PIC X(5).
           05  CLAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-FILLER          PIC X(17).
