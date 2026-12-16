      * ==================================================================
      * COPYBOOK : CLAP0776 - NORDIC1PROJECT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP0776.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAUSE-NO             PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(12).
           05  CLAP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAP-CANCELLED-FLAG        PIC X.
           05  CLAP-UPDATED-TS            PIC X(26).
           05  CLAP-APPROVED-FLAG         PIC X.
           05  CLAP-PRIORITY              PIC S9(9) COMP.
           05  CLAP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAP-STATUS-CODE           PIC X(3).
           05  CLAP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAP-COUNTRY-CODE          PIC X(2).
           05  CLAP-LINE-COUNT            PIC S9(9) COMP.
           05  CLAP-SETTLEMENT-DATE       PIC 9(8).
           05  CLAP-SETTLEMENT-DATE-R REDEFINES CLAP-SETTLEMENT-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-FILLER          PIC X(34).
