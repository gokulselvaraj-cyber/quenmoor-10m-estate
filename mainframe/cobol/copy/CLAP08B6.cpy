      * ==================================================================
      * COPYBOOK : CLAP08B6 - GULF1PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP08B6.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(10).
           05  CLAP-STATUS-CODE           PIC X(3).
           05  CLAP-LINE-COUNT            PIC S9(9) COMP.
           05  CLAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-VESSEL-NAME           PIC X(40).
           05  CLAP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAP-QUANTITY              PIC S9(9) COMP.
           05  CLAP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-CREATED-BY            PIC X(12).
           05  CLAP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAP-FILLER          PIC X(34).
