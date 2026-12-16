      * ==================================================================
      * COPYBOOK : STAI02JL - NORDIC INLAND STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAI02JL.
           05  STAI-REC-TYPE        PIC X(2).
           05  STAI-STATEMENT-NO          PIC X(12).
           05  STAI-INLAND-REF            PIC X(16).
           05  STAI-CARGO-CLASS           PIC X(4).
           05  STAI-APPROVED-FLAG         PIC X.
           05  STAI-PORT-OF-LOADING       PIC X(5).
           05  STAI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAI-EXPIRY-DATE           PIC 9(8).
           05  STAI-EXPIRY-DATE-R REDEFINES STAI-EXPIRY-DATE.
               10  STAI-YYYY  PIC 9(4).
               10  STAI-MM    PIC 99.
               10  STAI-DD    PIC 99.
           05  STAI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAI-FILLER          PIC X(25).
