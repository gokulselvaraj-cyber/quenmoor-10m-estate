      * ==================================================================
      * COPYBOOK : RATL03G4 - GULF LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL03G4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(12).
           05  RATL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-EFFECTIVE-DATE        PIC 9(8).
           05  RATL-EFFECTIVE-DATE-R REDEFINES RATL-EFFECTIVE-DATE.
               10  RATL-YYYY  PIC 9(4).
               10  RATL-MM    PIC 99.
               10  RATL-DD    PIC 99.
           05  RATL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATL-PORT-OF-LOADING       PIC X(5).
           05  RATL-SURVEYOR-REF          PIC X(12).
           05  RATL-LIEN-FLAG             PIC X.
           05  RATL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATL-UPDATED-TS            PIC X(26).
           05  RATL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATL-FILLER          PIC X(20).
