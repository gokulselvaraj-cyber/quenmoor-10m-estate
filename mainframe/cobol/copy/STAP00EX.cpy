      * ==================================================================
      * COPYBOOK : STAP00EX - PROJECT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAP00EX.
           05  STAP-REC-TYPE        PIC X(2).
           05  STAP-STATEMENT-NO          PIC X(12).
           05  STAP-PROJECT-REF           PIC X(12).
           05  STAP-LINE-COUNT            PIC S9(9) COMP.
           05  STAP-PORT-OF-LOADING       PIC X(5).
           05  STAP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAP-STATUS-CODE           PIC X(3).
           05  STAP-CARGO-CLASS           PIC X(4).
           05  STAP-EXPIRY-DATE           PIC 9(8).
           05  STAP-EXPIRY-DATE-R REDEFINES STAP-EXPIRY-DATE.
               10  STAP-YYYY  PIC 9(4).
               10  STAP-MM    PIC 99.
               10  STAP-DD    PIC 99.
           05  STAP-VESSEL-NAME           PIC X(40).
           05  STAP-FILLER          PIC X(25).
