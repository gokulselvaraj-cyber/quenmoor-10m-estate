      * ==================================================================
      * COPYBOOK : CLAC03MU - GULF CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC03MU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(12).
           05  CLAC-LINE-COUNT            PIC S9(9) COMP.
           05  CLAC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAC-VESSEL-NAME           PIC X(40).
           05  CLAC-PORT-OF-LOADING       PIC X(5).
           05  CLAC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAC-EXPIRY-DATE           PIC 9(8).
           05  CLAC-EXPIRY-DATE-R REDEFINES CLAC-EXPIRY-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-SURVEYOR-REF          PIC X(12).
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAC-LIEN-FLAG             PIC X.
           05  CLAC-FILLER          PIC X(22).
