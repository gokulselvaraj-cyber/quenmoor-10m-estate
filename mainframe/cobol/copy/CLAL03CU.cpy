      * ==================================================================
      * COPYBOOK : CLAL03CU - GULF LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL03CU.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(12).
           05  CLAL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAL-LINE-COUNT            PIC S9(9) COMP.
           05  CLAL-INSURED-NAME          PIC X(60).
           05  CLAL-EXPIRY-DATE           PIC 9(8).
           05  CLAL-EXPIRY-DATE-R REDEFINES CLAL-EXPIRY-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-VESSEL-NAME           PIC X(40).
           05  CLAL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAL-FILLER          PIC X(22).
