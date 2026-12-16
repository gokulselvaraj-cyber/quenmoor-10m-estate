      * ==================================================================
      * COPYBOOK : STAP00YX - EMEA PROJECT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAP00YX.
           05  STAP-REC-TYPE        PIC X(2).
           05  STAP-STATEMENT-NO          PIC X(12).
           05  STAP-PROJECT-REF           PIC X(12).
           05  STAP-PORT-OF-DISCHARGE     PIC X(5).
           05  STAP-VESSEL-NAME           PIC X(40).
           05  STAP-TREATY-REF            PIC X(12).
           05  STAP-QUANTITY              PIC S9(9) COMP.
           05  STAP-VOYAGE-REF            PIC X(16).
           05  STAP-EFFECTIVE-DATE        PIC 9(8).
           05  STAP-EFFECTIVE-DATE-R REDEFINES STAP-EFFECTIVE-DATE.
               10  STAP-YYYY  PIC 9(4).
               10  STAP-MM    PIC 99.
               10  STAP-DD    PIC 99.
           05  STAP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAP-PERIL-CODE            PIC X(4).
           05  STAP-FILLER          PIC X(25).
