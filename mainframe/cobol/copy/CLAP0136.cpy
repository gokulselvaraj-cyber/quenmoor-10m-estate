      * ==================================================================
      * COPYBOOK : CLAP0136 - EMEA PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP0136.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(16).
           05  CLAP-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAP-PRIORITY              PIC S9(9) COMP.
           05  CLAP-TREATY-REF            PIC X(12).
           05  CLAP-PORT-OF-LOADING       PIC X(5).
           05  CLAP-VESSEL-NAME           PIC X(40).
           05  CLAP-EFFECTIVE-DATE        PIC 9(8).
           05  CLAP-EFFECTIVE-DATE-R REDEFINES CLAP-EFFECTIVE-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-BROKER-REF            PIC X(14).
           05  CLAP-SURVEYOR-REF          PIC X(12).
           05  CLAP-CONTACT-EMAIL         PIC X(80).
           05  CLAP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAP-APPROVED-FLAG         PIC X.
           05  CLAP-FILLER          PIC X(34).
