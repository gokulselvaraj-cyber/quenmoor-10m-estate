      * ==================================================================
      * COPYBOOK : PORH03UQ - GULF HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH03UQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(16).
           05  PORH-QUANTITY              PIC S9(9) COMP.
           05  PORH-CREATED-TS            PIC X(26).
           05  PORH-REMARKS               PIC X(120).
           05  PORH-INSURED-NAME          PIC X(60).
           05  PORH-PORT-OF-DISCHARGE     PIC X(5).
           05  PORH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORH-EFFECTIVE-DATE        PIC 9(8).
           05  PORH-EFFECTIVE-DATE-R REDEFINES PORH-EFFECTIVE-DATE.
               10  PORH-YYYY  PIC 9(4).
               10  PORH-MM    PIC 99.
               10  PORH-DD    PIC 99.
           05  PORH-LINE-COUNT            PIC S9(9) COMP.
           05  PORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORH-FILLER          PIC X(18).
