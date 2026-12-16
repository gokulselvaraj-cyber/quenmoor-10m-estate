      * ==================================================================
      * COPYBOOK : INCL06DD - AMER1LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL06DD.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(16).
           05  INCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCL-LINE-COUNT            PIC S9(9) COMP.
           05  INCL-STATUS-CODE           PIC X(3).
           05  INCL-SETTLEMENT-DATE       PIC 9(8).
           05  INCL-SETTLEMENT-DATE-R REDEFINES INCL-SETTLEMENT-DATE.
               10  INCL-YYYY  PIC 9(4).
               10  INCL-MM    PIC 99.
               10  INCL-DD    PIC 99.
           05  INCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCL-PORT-OF-LOADING       PIC X(5).
           05  INCL-CARGO-CLASS           PIC X(4).
           05  INCL-REMARKS               PIC X(120).
           05  INCL-PERIL-CODE            PIC X(4).
           05  INCL-FILLER          PIC X(17).
