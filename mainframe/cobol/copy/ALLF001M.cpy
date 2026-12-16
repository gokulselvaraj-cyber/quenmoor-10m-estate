      * ==================================================================
      * COPYBOOK : ALLF001M - FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF001M.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(12).
           05  ALLF-EFFECTIVE-DATE        PIC 9(8).
           05  ALLF-EFFECTIVE-DATE-R REDEFINES ALLF-EFFECTIVE-DATE.
               10  ALLF-YYYY  PIC 9(4).
               10  ALLF-MM    PIC 99.
               10  ALLF-DD    PIC 99.
           05  ALLF-CARGO-CLASS           PIC X(4).
           05  ALLF-CREATED-TS            PIC X(26).
           05  ALLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLF-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLF-SETTLEMENT-DATE       PIC 9(8).
           05  ALLF-SETTLEMENT-DATE-R REDEFINES ALLF-SETTLEMENT-DATE.
               10  ALLF-YYYY  PIC 9(4).
               10  ALLF-MM    PIC 99.
               10  ALLF-DD    PIC 99.
           05  ALLF-LINE-COUNT            PIC S9(9) COMP.
           05  ALLF-UPDATED-TS            PIC X(26).
           05  ALLF-FILLER          PIC X(26).
