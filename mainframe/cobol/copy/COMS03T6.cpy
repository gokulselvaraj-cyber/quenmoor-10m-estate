      * ==================================================================
      * COPYBOOK : COMS03T6 - GULF STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS03T6.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(16).
           05  COMS-CARGO-CLASS           PIC X(4).
           05  COMS-COUNTRY-CODE          PIC X(2).
           05  COMS-LINE-COUNT            PIC S9(9) COMP.
           05  COMS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMS-PORT-OF-LOADING       PIC X(5).
           05  COMS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMS-CREATED-BY            PIC X(12).
           05  COMS-CANCELLED-FLAG        PIC X.
           05  COMS-UPDATED-TS            PIC X(26).
           05  COMS-FILLER          PIC X(34).
