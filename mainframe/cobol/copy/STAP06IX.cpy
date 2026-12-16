      * ==================================================================
      * COPYBOOK : STAP06IX - AMER1PROJECT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAP06IX.
           05  STAP-REC-TYPE        PIC X(2).
           05  STAP-STATEMENT-NO          PIC X(12).
           05  STAP-PROJECT-REF           PIC X(12).
           05  STAP-CONTACT-EMAIL         PIC X(80).
           05  STAP-LINE-COUNT            PIC S9(9) COMP.
           05  STAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAP-TREATY-REF            PIC X(12).
           05  STAP-PERIL-CODE            PIC X(4).
           05  STAP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAP-PORT-OF-LOADING       PIC X(5).
           05  STAP-CARGO-CLASS           PIC X(4).
           05  STAP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAP-CURRENCY-CODE         PIC X(3).
           05  STAP-FILLER          PIC X(25).
