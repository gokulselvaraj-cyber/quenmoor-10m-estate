      * ==================================================================
      * COPYBOOK : ALLR076A - NORDIC1REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR076A.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(12).
           05  ALLR-UPDATED-TS            PIC X(26).
           05  ALLR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLR-QUANTITY              PIC S9(9) COMP.
           05  ALLR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLR-EXPIRY-DATE           PIC 9(8).
           05  ALLR-EXPIRY-DATE-R REDEFINES ALLR-EXPIRY-DATE.
               10  ALLR-YYYY  PIC 9(4).
               10  ALLR-MM    PIC 99.
               10  ALLR-DD    PIC 99.
           05  ALLR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLR-CREATED-TS            PIC X(26).
           05  ALLR-LINE-COUNT            PIC S9(9) COMP.
           05  ALLR-FILLER          PIC X(26).
