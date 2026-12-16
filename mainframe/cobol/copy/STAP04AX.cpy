      * ==================================================================
      * COPYBOOK : STAP04AX - BALTIC PROJECT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAP04AX.
           05  STAP-REC-TYPE        PIC X(2).
           05  STAP-STATEMENT-NO          PIC X(12).
           05  STAP-PROJECT-REF           PIC X(16).
           05  STAP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAP-PORT-OF-LOADING       PIC X(5).
           05  STAP-CONTACT-EMAIL         PIC X(80).
           05  STAP-SURVEYOR-REF          PIC X(12).
           05  STAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAP-LIEN-FLAG             PIC X.
           05  STAP-EXPIRY-DATE           PIC 9(8).
           05  STAP-EXPIRY-DATE-R REDEFINES STAP-EXPIRY-DATE.
               10  STAP-YYYY  PIC 9(4).
               10  STAP-MM    PIC 99.
               10  STAP-DD    PIC 99.
           05  STAP-FILLER          PIC X(25).
