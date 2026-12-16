      * ==================================================================
      * COPYBOOK : CLAP05J6 - EMEA1PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP05J6.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(12).
           05  CLAP-APPROVED-FLAG         PIC X.
           05  CLAP-COUNTRY-CODE          PIC X(2).
           05  CLAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAP-EXPIRY-DATE           PIC 9(8).
           05  CLAP-EXPIRY-DATE-R REDEFINES CLAP-EXPIRY-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-STATUS-CODE           PIC X(3).
           05  CLAP-CURRENCY-CODE         PIC X(3).
           05  CLAP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAP-FILLER          PIC X(34).
