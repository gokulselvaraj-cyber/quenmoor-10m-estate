      * ==================================================================
      * COPYBOOK : CLAP01N6 - APAC PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP01N6.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(16).
           05  CLAP-CREATED-BY            PIC X(12).
           05  CLAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-TREATY-REF            PIC X(12).
           05  CLAP-CONTACT-EMAIL         PIC X(80).
           05  CLAP-EXPIRY-DATE           PIC 9(8).
           05  CLAP-EXPIRY-DATE-R REDEFINES CLAP-EXPIRY-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-PORT-OF-LOADING       PIC X(5).
           05  CLAP-SURVEYOR-REF          PIC X(12).
           05  CLAP-UPDATED-TS            PIC X(26).
           05  CLAP-REMARKS               PIC X(120).
           05  CLAP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAP-FILLER          PIC X(34).
