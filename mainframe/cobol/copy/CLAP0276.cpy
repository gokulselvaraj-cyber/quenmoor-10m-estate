      * ==================================================================
      * COPYBOOK : CLAP0276 - AMER PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP0276.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(10).
           05  CLAP-CURRENCY-CODE         PIC X(3).
           05  CLAP-LIEN-FLAG             PIC X.
           05  CLAP-VOYAGE-REF            PIC X(16).
           05  CLAP-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAP-SURVEYOR-REF          PIC X(12).
           05  CLAP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAP-STATUS-CODE           PIC X(3).
           05  CLAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-COUNTRY-CODE          PIC X(2).
           05  CLAP-QUANTITY              PIC S9(9) COMP.
           05  CLAP-FILLER          PIC X(34).
