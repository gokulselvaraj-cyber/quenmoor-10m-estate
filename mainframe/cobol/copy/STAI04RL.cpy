      * ==================================================================
      * COPYBOOK : STAI04RL - LEVANT INLAND STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAI04RL.
           05  STAI-REC-TYPE        PIC X(2).
           05  STAI-STATEMENT-NO          PIC X(12).
           05  STAI-INLAND-REF            PIC X(16).
           05  STAI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAI-VESSEL-NAME           PIC X(40).
           05  STAI-CREATED-BY            PIC X(12).
           05  STAI-CARGO-CLASS           PIC X(4).
           05  STAI-SURVEYOR-REF          PIC X(12).
           05  STAI-EXPIRY-DATE           PIC 9(8).
           05  STAI-EXPIRY-DATE-R REDEFINES STAI-EXPIRY-DATE.
               10  STAI-YYYY  PIC 9(4).
               10  STAI-MM    PIC 99.
               10  STAI-DD    PIC 99.
           05  STAI-CANCELLED-FLAG        PIC X.
           05  STAI-APPROVED-FLAG         PIC X.
           05  STAI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAI-INSURED-NAME          PIC X(60).
           05  STAI-FILLER          PIC X(25).
