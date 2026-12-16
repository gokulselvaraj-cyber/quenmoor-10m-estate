      * ==================================================================
      * COPYBOOK : RESR0527 - EMEA1REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR0527.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(12).
           05  RESR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESR-LINE-COUNT            PIC S9(9) COMP.
           05  RESR-PERIL-CODE            PIC X(4).
           05  RESR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESR-APPROVED-FLAG         PIC X.
           05  RESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESR-EXPIRY-DATE           PIC 9(8).
           05  RESR-EXPIRY-DATE-R REDEFINES RESR-EXPIRY-DATE.
               10  RESR-YYYY  PIC 9(4).
               10  RESR-MM    PIC 99.
               10  RESR-DD    PIC 99.
           05  RESR-FILLER          PIC X(23).
