      * ==================================================================
      * COPYBOOK : ALLF05LM - APAC1FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF05LM.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(10).
           05  ALLF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLF-CURRENCY-CODE         PIC X(3).
           05  ALLF-EFFECTIVE-DATE        PIC 9(8).
           05  ALLF-EFFECTIVE-DATE-R REDEFINES ALLF-EFFECTIVE-DATE.
               10  ALLF-YYYY  PIC 9(4).
               10  ALLF-MM    PIC 99.
               10  ALLF-DD    PIC 99.
           05  ALLF-QUANTITY              PIC S9(9) COMP.
           05  ALLF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLF-APPROVED-FLAG         PIC X.
           05  ALLF-INSURED-NAME          PIC X(60).
           05  ALLF-CREATED-TS            PIC X(26).
           05  ALLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLF-REMARKS               PIC X(120).
           05  ALLF-CONTACT-EMAIL         PIC X(80).
           05  ALLF-FILLER          PIC X(26).
