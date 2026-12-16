      * ==================================================================
      * COPYBOOK : RATL0544 - EMEA1LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL0544.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(10).
           05  RATL-EFFECTIVE-DATE        PIC 9(8).
           05  RATL-EFFECTIVE-DATE-R REDEFINES RATL-EFFECTIVE-DATE.
               10  RATL-YYYY  PIC 9(4).
               10  RATL-MM    PIC 99.
               10  RATL-DD    PIC 99.
           05  RATL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-CREATED-TS            PIC X(26).
           05  RATL-STATUS-CODE           PIC X(3).
           05  RATL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATL-LINE-COUNT            PIC S9(9) COMP.
           05  RATL-PRIORITY              PIC S9(9) COMP.
           05  RATL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATL-FILLER          PIC X(20).
