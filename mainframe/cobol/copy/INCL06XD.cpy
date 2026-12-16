      * ==================================================================
      * COPYBOOK : INCL06XD - NORDIC1LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL06XD.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(16).
           05  INCL-CREATED-TS            PIC X(26).
           05  INCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCL-APPROVED-FLAG         PIC X.
           05  INCL-CARGO-CLASS           PIC X(4).
           05  INCL-PRIORITY              PIC S9(9) COMP.
           05  INCL-CURRENCY-CODE         PIC X(3).
           05  INCL-LIEN-FLAG             PIC X.
           05  INCL-FILLER          PIC X(17).
