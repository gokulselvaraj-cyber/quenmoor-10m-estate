      * ==================================================================
      * COPYBOOK : ALLF065M - AMER1FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF065M.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(10).
           05  ALLF-LINE-COUNT            PIC S9(9) COMP.
           05  ALLF-SETTLEMENT-DATE       PIC 9(8).
           05  ALLF-SETTLEMENT-DATE-R REDEFINES ALLF-SETTLEMENT-DATE.
               10  ALLF-YYYY  PIC 9(4).
               10  ALLF-MM    PIC 99.
               10  ALLF-DD    PIC 99.
           05  ALLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLF-SURVEYOR-REF          PIC X(12).
           05  ALLF-TREATY-REF            PIC X(12).
           05  ALLF-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLF-CONTACT-EMAIL         PIC X(80).
           05  ALLF-FILLER          PIC X(26).
