      * ==================================================================
      * COPYBOOK : RESM05W7 - APAC1MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM05W7.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(10).
           05  RESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESM-PORT-OF-DISCHARGE     PIC X(5).
           05  RESM-SETTLEMENT-DATE       PIC 9(8).
           05  RESM-SETTLEMENT-DATE-R REDEFINES RESM-SETTLEMENT-DATE.
               10  RESM-YYYY  PIC 9(4).
               10  RESM-MM    PIC 99.
               10  RESM-DD    PIC 99.
           05  RESM-EFFECTIVE-DATE        PIC 9(8).
           05  RESM-EFFECTIVE-DATE-R REDEFINES RESM-EFFECTIVE-DATE.
               10  RESM-YYYY  PIC 9(4).
               10  RESM-MM    PIC 99.
               10  RESM-DD    PIC 99.
           05  RESM-STATUS-CODE           PIC X(3).
           05  RESM-PORT-OF-LOADING       PIC X(5).
           05  RESM-APPROVED-FLAG         PIC X.
           05  RESM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESM-REMARKS               PIC X(120).
           05  RESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESM-UPDATED-TS            PIC X(26).
           05  RESM-FILLER          PIC X(23).
