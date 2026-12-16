      * ==================================================================
      * COPYBOOK : CLAP06N6 - AMER1PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP06N6.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(12).
           05  CLAP-VESSEL-NAME           PIC X(40).
           05  CLAP-CREATED-TS            PIC X(26).
           05  CLAP-LIEN-FLAG             PIC X.
           05  CLAP-COUNTRY-CODE          PIC X(2).
           05  CLAP-PERIL-CODE            PIC X(4).
           05  CLAP-LINE-COUNT            PIC S9(9) COMP.
           05  CLAP-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAP-STATUS-CODE           PIC X(3).
           05  CLAP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAP-FILLER          PIC X(34).
