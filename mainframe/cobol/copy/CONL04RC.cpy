      * ==================================================================
      * COPYBOOK : CONL04RC - LEVANT LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL04RC.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(12).
           05  CONL-QUANTITY              PIC S9(9) COMP.
           05  CONL-CONTACT-EMAIL         PIC X(80).
           05  CONL-PORT-OF-LOADING       PIC X(5).
           05  CONL-LINE-COUNT            PIC S9(9) COMP.
           05  CONL-UPDATED-TS            PIC X(26).
           05  CONL-EXPIRY-DATE           PIC 9(8).
           05  CONL-EXPIRY-DATE-R REDEFINES CONL-EXPIRY-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-CARGO-CLASS           PIC X(4).
           05  CONL-FILLER          PIC X(16).
