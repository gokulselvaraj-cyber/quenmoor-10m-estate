      * ==================================================================
      * COPYBOOK : STAF0039 - FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF0039.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(16).
           05  STAF-SURVEYOR-REF          PIC X(12).
           05  STAF-CANCELLED-FLAG        PIC X.
           05  STAF-CREATED-TS            PIC X(26).
           05  STAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAF-CONTACT-EMAIL         PIC X(80).
           05  STAF-PORT-OF-DISCHARGE     PIC X(5).
           05  STAF-CREATED-BY            PIC X(12).
           05  STAF-FILLER          PIC X(37).
