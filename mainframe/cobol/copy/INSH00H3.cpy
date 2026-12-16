      * ==================================================================
      * COPYBOOK : INSH00H3 - HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH00H3.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(16).
           05  INSH-UPDATED-TS            PIC X(26).
           05  INSH-REMARKS               PIC X(120).
           05  INSH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSH-QUANTITY              PIC S9(9) COMP.
           05  INSH-EXPIRY-DATE           PIC 9(8).
           05  INSH-EXPIRY-DATE-R REDEFINES INSH-EXPIRY-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-LIEN-FLAG             PIC X.
           05  INSH-FILLER          PIC X(31).
