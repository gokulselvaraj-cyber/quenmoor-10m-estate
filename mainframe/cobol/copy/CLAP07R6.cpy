      * ==================================================================
      * COPYBOOK : CLAP07R6 - IBERIA1PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP07R6.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(16).
           05  CLAP-QUANTITY              PIC S9(9) COMP.
           05  CLAP-CREATED-TS            PIC X(26).
           05  CLAP-VESSEL-NAME           PIC X(40).
           05  CLAP-PRIORITY              PIC S9(9) COMP.
           05  CLAP-APPROVED-FLAG         PIC X.
           05  CLAP-SURVEYOR-REF          PIC X(12).
           05  CLAP-EXPIRY-DATE           PIC 9(8).
           05  CLAP-EXPIRY-DATE-R REDEFINES CLAP-EXPIRY-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-CURRENCY-CODE         PIC X(3).
           05  CLAP-FILLER          PIC X(34).
