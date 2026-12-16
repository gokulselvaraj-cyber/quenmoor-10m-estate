      * ==================================================================
      * COPYBOOK : INCL07HD - IBERIA1LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL07HD.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(10).
           05  INCL-SURVEYOR-REF          PIC X(12).
           05  INCL-BROKER-REF            PIC X(14).
           05  INCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCL-PRIORITY              PIC S9(9) COMP.
           05  INCL-UPDATED-TS            PIC X(26).
           05  INCL-PORT-OF-LOADING       PIC X(5).
           05  INCL-LINE-COUNT            PIC S9(9) COMP.
           05  INCL-CREATED-TS            PIC X(26).
           05  INCL-EFFECTIVE-DATE        PIC 9(8).
           05  INCL-EFFECTIVE-DATE-R REDEFINES INCL-EFFECTIVE-DATE.
               10  INCL-YYYY  PIC 9(4).
               10  INCL-MM    PIC 99.
               10  INCL-DD    PIC 99.
           05  INCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCL-FILLER          PIC X(17).
