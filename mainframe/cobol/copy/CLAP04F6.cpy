      * ==================================================================
      * COPYBOOK : CLAP04F6 - BALTIC PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP04F6.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(12).
           05  CLAP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-PRIORITY              PIC S9(9) COMP.
           05  CLAP-CURRENCY-CODE         PIC X(3).
           05  CLAP-STATUS-CODE           PIC X(3).
           05  CLAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-CONTACT-EMAIL         PIC X(80).
           05  CLAP-CANCELLED-FLAG        PIC X.
           05  CLAP-UPDATED-TS            PIC X(26).
           05  CLAP-FILLER          PIC X(34).
